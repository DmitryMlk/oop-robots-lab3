#ifndef ROBOT_GAME_LIMITED_VALUE_H
#define ROBOT_GAME_LIMITED_VALUE_H
class LimitedValue{
public:
	explicit LimitedValue(int maximum);
	LimitedValue(int current, int maximum);

	int getCurrent() const;
	int getMaximum() const;
	bool isEmpty() const;

	void increase(int amount);
	void decrease(int amount);
	bool trySpend(int amount);
	void fill();
	void setMaximum(int maximum);

private:
	void requireNonNegativeAmount(int amount) const;
	void requirePositiveMaximum(int maximum) const;

	int current_;
	int maximum_;
};

#endif
