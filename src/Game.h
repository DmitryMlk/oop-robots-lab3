#ifndef ROBOT_GAME_GAME_H
#define ROBOT_GAME_GAME_H

#include <cstddef>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "AbilityProgression.h"
#include "DifficultySettings.h"
#include "GameReporter.h"
#include "GameSession.h"
#include "GameSnapshot.h"
#include "Level.h"
#include "LevelTransition.h"
#include "PlayerActions.h"
#include "RobotFactory.h"
#include "Team.h"
#include "TurnProcessor.h"
#include "TurnState.h"

// LevelSource отвечает за уровни: getMode(), getLevelCount(), hasLevel(n), createLevel(n, сложность, репортёр)
template<typename LevelSource>
class Game final : public GameSession{
public:
	Game(LevelSource levelSource, DifficultySettings difficulty, const GameReporter& reporter)
		: levelSource_(std::move(levelSource)),
		difficulty_(std::move(difficulty)),
		reporter_(reporter),
		playerActions_(reporter_, difficulty_),
		turnProcessor_(reporter_, difficulty_),
		levelTransition_(reporter_, difficulty_),
		phase_(GamePhase::PlayerTurn),
		reportedPlayerRank_(1){
		if(!levelSource_.hasLevel(FirstLevelNumber)){
			throw std::invalid_argument("Источник уровней не содержит ни одного уровня");
		}
		level_ = levelSource_.createLevel(FirstLevelNumber, difficulty_, reporter_);
		level_->getRegistry().addRobot(robotFactory_.createPlayer(), level_->getPlayerStart());
		reportLevelStart();
		refreshState();
	}

	Game(LevelSource levelSource, const GameSnapshot& snapshot, const GameReporter& reporter)
		: levelSource_(std::move(levelSource)),
		difficulty_(snapshot.difficulty),
		reporter_(reporter),
		playerActions_(reporter_, difficulty_),
		turnProcessor_(reporter_, difficulty_),
		levelTransition_(reporter_, difficulty_),
		turn_(snapshot.turn),
		phase_(GamePhase::PlayerTurn),
		reportedPlayerRank_(1){
		if(!levelSource_.hasLevel(snapshot.levelNumber)){
			throw std::invalid_argument("Номер уровня в сохранении не подходит для выбранного режима");
		}
		const PlacedRobotState& playerState = findPlayerState(snapshot);
		level_ = std::make_unique<Level>(snapshot.levelNumber, snapshot.field, playerState.position, reporter_);
		for(const PlacedRobotState& placedRobot : snapshot.robots){
			level_->getRegistry().addRobot(robotFactory_.restore(placedRobot.state), placedRobot.position);
		}
		reportedPlayerRank_ = playerState.state.stats.rank;
		refreshState();
	}

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	GamePhase getPhase() const override{
		return phase_;
	}

	GameMode getMode() const override{
		return levelSource_.getMode();
	}

	std::optional<int> getLevelCount() const override{
		return levelSource_.getLevelCount();
	}

	const Level& getLevel() const override{
		return *level_;
	}

	const TurnState& getTurnState() const override{
		return turn_;
	}

	const DifficultySettings& getDifficulty() const override{
		return difficulty_;
	}

	std::vector<RankReward> getAvailableRewards() const override{
		return collectRewards(getPlayer());
	}

	void movePlayer(Direction direction) override{
		if(requirePhase(GamePhase::PlayerTurn)){
			playerActions_.move(*level_, direction);
			refreshState();
		}
	}

	void useAbility(std::size_t index, const std::optional<Position>& target) override{
		if(requirePhase(GamePhase::PlayerTurn)){
			playerActions_.useAbility(*level_, turn_, index, target);
			refreshState();
		}
	}

	void useItem(std::size_t index) override{
		if(requirePhase(GamePhase::PlayerTurn)){
			playerActions_.useItem(*level_, index);
			refreshState();
		}
	}

	void endTurn() override{
		if(requirePhase(GamePhase::PlayerTurn)){
			turnProcessor_.finishTurn(*level_, turn_);
			refreshState();
		}
	}

	void chooseReward(std::size_t index) override{
		if(!requirePhase(GamePhase::ChoosingReward)){
			return;
		}
		std::vector<RankReward> rewards = getAvailableRewards();
		if(index >= rewards.size()){
			reporter_.reportGameError("Нет награды с номером " + std::to_string(index + 1));
			return;
		}
		Robot& player = getPlayer();
		player.takeRankReward();
		progression_.applyReward(player, rewards[index]);
		reporter_.reportRewardChosen(rewards[index]);
		refreshState();
	}

	GameSnapshot createSnapshot() const override{
		GameSnapshot snapshot{getMode(), difficulty_, level_->getNumber(), turn_, level_->getField(), {}};
		const RegistryRobot& registry = level_->getRegistry();
		for(const Robot* robot : registry.getAllRobots()){
			snapshot.robots.push_back(PlacedRobotState{robot->getPosition(), robot->captureState()});
		}
		return snapshot;
	}

private:
	bool requirePhase(GamePhase expectedPhase) const{
		if(phase_ != expectedPhase){
			reporter_.reportGameError("Сейчас это действие недоступно");
			return false;
		}
		return true;
	}

	void refreshState(){
		level_->getRegistry().removeDestroyedRobots();
		Robot* player = level_->findPlayer();
		if(player == nullptr || !player->isAlive()){
			phase_ = GamePhase::Defeat;
			reporter_.reportGameInfo("Робот игрока уничтожен. Поражение");
			return;
		}
		reportRankUp(*player);
		if(resolvePendingRewards(*player)){
			phase_ = GamePhase::ChoosingReward;
			return;
		}
		if(level_->isCleared()){
			completeLevel();
			return;
		}
		phase_ = GamePhase::PlayerTurn;
	}

	void reportRankUp(const Robot& player){
		if(player.getRank() > reportedPlayerRank_){
			reportedPlayerRank_ = player.getRank();
			reporter_.reportGameInfo("Ранг игрока повышен до " + std::to_string(reportedPlayerRank_));
		}
	}

	std::vector<RankReward> collectRewards(const Robot& player) const{
		return progression_.getAvailableRewards(player, difficulty_.allowsAbilityUpgrades());
	}

	bool resolvePendingRewards(Robot& player) const{
		while(player.hasRankReward()){
			if(!collectRewards(player).empty()){
				return true;
			}
			player.takeRankReward();
			reporter_.reportGameInfo("Награда за ранг пропущена: все способности получены, а улучшать их запрещено");
		}
		return false;
	}

	void completeLevel(){
		int nextNumber = level_->getNumber() + 1;
		reporter_.reportGameInfo("Уровень " + std::to_string(level_->getNumber()) + " пройден");
		if(!levelSource_.hasLevel(nextNumber)){
			phase_ = GamePhase::Victory;
			reporter_.reportGameInfo("Все уровни пройдены. Победа");
			return;
		}
		std::unique_ptr<Level> nextLevel = levelSource_.createLevel(nextNumber, difficulty_, reporter_);
		levelTransition_.movePlayer(*level_, *nextLevel);
		level_ = std::move(nextLevel);
		turn_ = TurnState();
		reportLevelStart();
		phase_ = GamePhase::PlayerTurn;
	}

	void reportLevelStart() const{
		std::optional<int> levelCount = levelSource_.getLevelCount();
		std::string total = levelCount ? " из " + std::to_string(*levelCount) : "";
		reporter_.reportGameInfo("Начат уровень " + std::to_string(level_->getNumber()) + total);
	}

	Robot& getPlayer() const{
		Robot* player = level_->findPlayer();
		if(player == nullptr){
			throw std::logic_error("На уровне нет робота игрока");
		}
		return *player;
	}

	const PlacedRobotState& findPlayerState(const GameSnapshot& snapshot) const{
		const PlacedRobotState* playerState = nullptr;
		for(const PlacedRobotState& placedRobot : snapshot.robots){
			if(placedRobot.state.team != Team::Player){
				continue;
			}
			if(playerState != nullptr){
				throw std::invalid_argument("В сохранении несколько роботов игрока");
			}
			playerState = &placedRobot;
		}
		if(playerState == nullptr){
			throw std::invalid_argument("В сохранении нет робота игрока");
		}
		return *playerState;
	}

	static constexpr int FirstLevelNumber = 1;

	LevelSource levelSource_;
	DifficultySettings difficulty_;
	const GameReporter& reporter_;
	RobotFactory robotFactory_;
	AbilityProgression progression_;
	PlayerActions playerActions_;
	TurnProcessor turnProcessor_;
	LevelTransition levelTransition_;
	std::unique_ptr<Level> level_;
	TurnState turn_;
	GamePhase phase_;
	int reportedPlayerRank_;
};

#endif
