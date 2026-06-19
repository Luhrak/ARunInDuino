#ifndef ITEM_H
#define ITEM_H

#include <Arduino.h>

class Item {
public:
  enum Slot {
    Mainhand,
    Offhand,
    Helmet,
    Chest,
    Boots,
    Trinket,
    Consumable,
    Pass
  };

  char* name;
  int8_t health, attack, defense, perception;
  Slot slot;

  Item(char* name, Slot slot, int8_t health, int8_t attack, int8_t defense, int8_t perception);

  char* Item::getName(void);
};

#endif