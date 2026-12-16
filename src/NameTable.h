#ifndef ROBOT_GAME_NAME_TABLE_H
#define ROBOT_GAME_NAME_TABLE_H

#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <utility>

// Таблица соответствия «имя в конфигурационном файле -> значение»
template<typename Value, std::size_t Size>
class NameTable{
public:
	constexpr explicit NameTable(const std::array<std::pair<const char*, Value>, Size>& entries) : entries_(entries){}

	std::optional<Value> find(const std::string& name) const{
		for(const auto& [entryName, value] : entries_){
			if(name == entryName){
				return value;
			}
		}
		return std::nullopt;
	}

private:
	std::array<std::pair<const char*, Value>, Size> entries_;
};

#endif
