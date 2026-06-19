#include "item.h"

Item::Item(char* name, Slot slot, int8_t health, int8_t attack, int8_t defense, int8_t perception):
  name(name), slot(slot), health(health), attack(attack), defense(defense), perception(perception) {}

char* Item::getName(void) {
  static char buffer[12]; 
  char slotIcon = ' ';
  switch (slot) {
    case Mainhand:   slotIcon = 'W'; break;
    case Offhand:    slotIcon = 'O'; break;
    case Helmet:     slotIcon = 'H'; break;
    case Chest:      slotIcon = 'C'; break;
    case Boots:      slotIcon = 'B'; break;
    case Trinket:    slotIcon = 'T'; break;
    case Consumable: slotIcon = '-'; break;
    case Pass:       slotIcon = 'x'; break;
    default:         slotIcon = ' '; break;
  }
  snprintf(buffer, sizeof(buffer), "%c %s", slotIcon, name);
  return buffer;
}