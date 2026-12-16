#ifndef ROBOT_GAME_STATUS_RECORD_H
#define ROBOT_GAME_STATUS_RECORD_H

#include "StatusKind.h"

struct StatusRecord{
	StatusKind kind;
	int strength;
	int parameter;
};

#endif
