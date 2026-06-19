#ifndef PLAYER_H
#define PLAYER_H

#include "fighter.h"
#include "inventory.h"

class Player : public Fighter {
public:
  uint16_t position = 0;
  Inventory inventory = Inventory();

  Player(char* name, int8_t health, int8_t attack, int8_t defense, int8_t perception);

    int8_t getHealth(void) override;
    int8_t getAttack(void) override;
    int8_t getDefense(void) override;
    int8_t getPerception(void) override;

    void setHealth(int8_t value);
    void setAttack(int8_t value);
    void setDefense(int8_t value);
    void setPerception(int8_t value);

  void reinitialise(int8_t healthVal, int8_t attackVal, int8_t defenseVal, int8_t perceptionVal);
};

#endif