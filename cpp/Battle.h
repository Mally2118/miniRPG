#pragma once

#include "Character.h"
#include "Monster.h"

bool heroAttacks(const Character& hero, const Monster& monster);
bool isHit(int attackerAgility, int defenderAgility);
void attack(Character& hero, Monster& monster);
void attack(Monster& monster, Character& hero);
bool startBattle(Character& hero, Monster& monster);