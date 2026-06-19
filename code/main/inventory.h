#ifndef INVENTORY_H
#define INVENTORY_H

#include "item.h"

class Inventory {
private:
  Item empty = Item("-empty-", Item::Consumable, 0, 0, 0, 0);
public:
  Item mainhand = Item("-empty-", Item::Mainhand, 0, 0, 0, 0);
  Item offhand = Item("-empty-", Item::Offhand, 0, 0, 0, 0);
  Item helmet = Item("-empty-", Item::Helmet, 0, 0, 0, 0);
  Item chest = Item("-empty-", Item::Chest, 0, 0, 0, 0);
  Item boots = Item("-empty-", Item::Boots, 0, 0, 0, 0);
  Item trinket = Item("-empty-", Item::Trinket, 0, 0, 0, 0);

  Inventory() {
  }

  int8_t getAttack(void);
  int8_t getDefense(void);
  int8_t getPerception(void);

  Item* slotFor(Item::Slot s);

  void equipItem(Item item);
  bool doesPlayerHaveItem(Item item);
  
  void getRandomItems(Item* items, int totalUniqueItems, Item out[4]);
  
  Item getDiffAfterEquip(Item item);
};

#endif