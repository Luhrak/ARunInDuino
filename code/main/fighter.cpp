#include "fighter.h"

Fighter::Fighter(char* name, int maxHealth, int attack, int defense, int perception)
  : name(name), maxHealth(maxHealth), health(maxHealth), attack(attack), defense(defense), perception(perception) {
    prepMult = 2;
    isPrepared = false;
  }

int8_t Fighter::getHealth(void){
  return health;
}

int8_t Fighter::getAttack(void){
  return attack;
}

int8_t Fighter::getDefense(void){
  return defense;
}

int8_t Fighter::getPerception(void){
  return perception;
}

void Fighter::startAction(int action, Fighter &target){
  setPrepState();

  switch(action){
    case attacking:
      attackAction(target);
      break;

    case defending:
      defendAction();
      break;

    case preparing:
      prepareAction();
      break;

    default:
      break;
  }
}

void Fighter::attackAction(Fighter &target){
  actionState = attacking;
  int8_t a = getAttack();
  int attackValue = isPrepared ? a * prepMult : a;

  target.takeDamage(attackValue);
}

void Fighter::defendAction(){
  actionState = defending;
}

void Fighter::prepareAction(){
  actionState = preparing;
}

void Fighter::specialAction(Fighter &target){
  actionState = special;
}

void Fighter::takeDamage(int damage){
  int8_t d = getDefense();

  int8_t defenseValue = isPrepared ? d * prepMult : d;
  
  if(actionState != defending){
    health -= damage;

  }else if(actionState == defending && damage > defenseValue){
    health -= (damage - defenseValue);
  }
}

// Disable prep state if prepped last turn, enable prep start if started prepping last turn
void Fighter::setPrepState(){
  if(isPrepared) isPrepared = false;
  if(actionState == preparing) isPrepared = true;
}