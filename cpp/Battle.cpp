#include "Battle.h"

#include <iostream>
#include <random>
#include <algorithm>

bool heroAttacksFirst(const Character& hero, const Monster& monster) {
    return hero.stats.agility >= monster.stats.agility;
}

bool isHit(int attackerAgility, int defenderAgility) {
    static std::mt19937 generator(
        std::random_device{}()
    );
    std::uniform_int_distribution<int> dist(
        1,
        attackerAgility + defenderAgility
    );
    int roll = dist(generator);
    return roll > defenderAgility;
}

void attack(Character& hero, Monster& monster) {
    std::cout << getClassName(hero.heroClass)
              << " attacks " << monster.name << "!\n";
    
    if (!isHit(hero.stats.agility, monster.stats.agility)) {
        std::cout << "Attack missed!\n";
        return;
    }
    int damage = getBaseDamage(hero);
    monster.health = std::max(
        0,
        monster.health - damage
    );
    std::cout << "Damage dealt: " << damage << '\n';
    std::cout << monster.name << " HP: "
              << monster.health << " / "
              << monster.maxHealth << '\n';
}

void attack(Monster& monster, Character& hero) {
    std::cout << getMonsterName(monster.type) << " attacks you!" << "\n";
    if (!isHit(monster.stats.agility, monster.stats.agility)) {
        std::cout << "Monster attack missed!\n";
        return;
    }
    int damage = getBaseDamage(monster);
    hero.health = std::max(
        0,
        hero.health - damage
    );
    std::cout << "Damage dealt: " << damage << '\n';
    std::cout << hero.health << " HP: "
              << hero.health << " / "
              << hero.maxHealth << '\n';
}

bool startBattle(Character& hero, Monster& monster) {
    std::cout << "\n=== BATTLE START ===\n";
    bool heroTurn = heroAttacksFirst(hero, monster);
    int turn = 1;
    while (hero.health > 0 && monster.health > 0) {
        std::cout << "\n--- TURN " << turn << " ---\n";
        if (heroTurn) {
            attack(hero, monster);
        } else {
            attack(monster, hero);
        }
        heroTurn = !heroTurn;
        turn++;
    }
    std::cout << "\n=== BATTLE END ===\n";
    return hero.health > 0;
}