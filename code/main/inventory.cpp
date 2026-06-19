#include "inventory.h"

int8_t Inventory::getAttack(void) {
  return mainhand.attack + offhand.attack + helmet.attack + chest.attack + boots.attack + trinket.attack;
};

int8_t Inventory::getDefense(void) {
  return mainhand.defense + offhand.defense + helmet.defense + chest.defense + boots.defense + trinket.defense;
};

int8_t Inventory::getPerception(void) {
  return mainhand.perception + offhand.perception + helmet.perception + chest.perception + boots.perception + trinket.perception;
};

Item* Inventory::slotFor(Item::Slot s) {
  // Helper Function to map the enum to the slots 
  switch (s) {
    case Item::Mainhand: return &mainhand;
    case Item::Offhand:  return &offhand;
    case Item::Helmet:   return &helmet;
    case Item::Chest:    return &chest;
    case Item::Boots:    return &boots;
    case Item::Trinket:  return &trinket;
    default: return nullptr;
  }
}

void Inventory::equipItem(Item item) {
  switch (item.slot) {
    case Item::Mainhand:
      mainhand = item;
      break;
    case Item::Offhand:
      offhand = item;
      break;
    case Item::Helmet:
      helmet = item;
      break;
    case Item::Chest:
      chest = item;
      break;
    case Item::Boots:
      boots = item;
      break;
    case Item::Trinket:
      trinket = item;
      break;
    case Item::Consumable:
      break;
    default:
      break;
  }
}

bool Inventory::doesPlayerHaveItem(Item item) {
  return (
    item.name == mainhand.name || 
    item.name == offhand.name || 
    item.name == helmet.name || 
    item.name == chest.name || 
    item.name == boots.name || 
    item.name == trinket.name 
  );
}

void Inventory::getRandomItems(Item* items, int totalUniqueItems, Item out[4]) {
  
  for (int i = 0; i < 3; i++) {
    Item randomItem = empty;
    bool duplicate;
    int tries = 0;  
  
    do {
      duplicate = false; 
      randomItem = items[random(totalUniqueItems)];

      for (int j = 0; j <= i; j++) {
        
        if (out[j].name == randomItem.name || doesPlayerHaveItem(randomItem)) {
          duplicate = true;
          break;
        }
      }
      tries++;
    } while (duplicate);
    
    out[i] = randomItem;
  } 
  // Last option always pass
  out[3] = Item("Pass", Item::Pass, 0, 0, 0, 0);
}

Item Inventory::getDiffAfterEquip(Item item) {
  if (item.slot == Item::Consumable) return item;

  Item* cur = slotFor(item.slot);
  if (!cur) return item; // defensive

  int8_t attackBefore = getAttack();
  int8_t defenseBefore = getDefense();
  int8_t perceptionBefore = getPerception();

  int8_t attackAfter = attackBefore - cur->attack + item.attack;
  int8_t defenseAfter = defenseBefore - cur->defense + item.defense;
  int8_t perceptionAfter = perceptionBefore - cur->perception + item.perception;

  int8_t attackDelta = attackAfter - attackBefore;
  int8_t defenseDelta = defenseAfter - defenseBefore;
  int8_t perceptionDelta = perceptionAfter - perceptionBefore;

  return Item(item.name, item.slot, item.health, attackDelta, defenseDelta, perceptionDelta);
}


