#include "player.h"

Player::Player(char* name, int8_t health, int8_t attack, int8_t defense, int8_t perception)
  : Fighter(name, health, attack, defense, perception) {}

int8_t Player::getHealth(void) {
  return health;
}

void Player::setHealth(int8_t value) {
  health = constrain(value, 0, 99);
}

int8_t Player::getAttack(void) {
  return attack + inventory.getAttack();
}

void Player::setAttack(int8_t value) {
  attack = constrain(value, 1, 99);
}

int8_t Player::getDefense(void) {
  return defense + inventory.getDefense();
}

void Player::setDefense(int8_t value) {
  defense = constrain(value, 1, 99);
}

int8_t Player::getPerception(void) {
  return perception + inventory.getPerception();
}

void Player::setPerception(int8_t value) {
  perception = constrain(value, 1, 99);
}

void Player::reinitialise(int8_t healthVal, int8_t attackVal, int8_t defenseVal, int8_t perceptionVal) {
  health = healthVal;
  attack = attackVal;
  defense = defenseVal; 
  perception = perceptionVal; 
  inventory = Inventory();
};
