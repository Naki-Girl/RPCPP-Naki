#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <string>

using namespace std;

constexpr int MAX_HP = 100;
constexpr int MAX_SP = 100;
constexpr int HEAL_AMOUNT = 50;
constexpr int HEAL_COST = 25;
constexpr int MIN_DAMAGE = 20;
constexpr int MAX_DAMAGE = 30;
constexpr int GUARD_REDUCTION = 10;  // guarded target takes 10 less damage

struct Character {
    string name;
    int hp = MAX_HP;
    int sp = MAX_SP;
    bool guarding = false;
};

mt19937 rng{random_device{}()};

int randomInt(int min, int max) {
    return uniform_int_distribution<int>(min, max)(rng);
}

void chooseNames(Character& player, Character& enemy) {
    cout << "NAME THE PROTAGONIST: ";
    getline(cin, player.name);

    cout << "NAME THE ENEMY: ";
    getline(cin, enemy.name);

    cout << "\n" << player.name << " VS " << enemy.name << "\n\n";
}

void attack(const Character& attacker, Character& target) {
    int damage = randomInt(MIN_DAMAGE, MAX_DAMAGE);
    if (target.guarding) {
        damage -= GUARD_REDUCTION;
    }
    target.hp -= damage;
    cout << attacker.name << " attacks " << target.name
    << " and deals " << damage << " damage!\n";
}

// Returns false if the character doesn't have enough SP
bool heal(Character& character) {
    if (character.sp < HEAL_COST) {
        cout << "NOT ENOUGH SP\n";
        return false;
    }
    int newHp = min(MAX_HP, character.hp + HEAL_AMOUNT);
    int healed = newHp - character.hp;
    character.hp = newHp;
    character.sp -= HEAL_COST;
    cout << character.name << " heals " << healed << " HP!\n";
    return true;
}

void playerAction(Character& player, Character& enemy) {
    int choice = 0;

    cout << "Choose an action:\n"
    << "1) Attack\n"
    << "2) Heal (+" << HEAL_AMOUNT << " HP, -" << HEAL_COST << " SP)\n"
    << "> ";

    // If the input is not a number, clear the error and discard it
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 0;
    }

    switch (choice) {
        case 1:
            attack(player, enemy);
            break;
        case 2:
            heal(player);
            break;
        default:
            cout << "Invalid choice.\n";
            break;
    }
}

void enemyAction(Character& enemy, Character& player) {
    // Only with low HP (< 51) the enemy may heal (50% chance), otherwise it always attacks
    bool wantsToHeal = false;
    if (enemy.hp < 51 && enemy.sp >= HEAL_COST) {
        wantsToHeal = (randomInt(0, 1) == 1);
    }

    if (wantsToHeal) {
        heal(enemy);
    } else {
        attack(enemy, player);
    }
}

void printStats(const Character& player, const Character& enemy) {
    cout << "\n" << player.name << " -> HP: " << player.hp << " | SP: " << player.sp << "\n"
    << enemy.name << " -> HP: " << enemy.hp << " | SP: " << enemy.sp << "\n\n";
}

int main() {
    Character player;
    Character enemy;

    chooseNames(player, enemy);

    while (player.hp > 0 && enemy.hp > 0) {
        playerAction(player, enemy);

        // A defeated enemy doesn't get to act
        if (enemy.hp > 0) {
            enemyAction(enemy, player);
        }

        printStats(player, enemy);
    }

    if (enemy.hp <= 0) {
        cout << player.name << " WINS!\n";
    } else {
        cout << enemy.name << " WINS!\n";
    }

    return 0;
}
