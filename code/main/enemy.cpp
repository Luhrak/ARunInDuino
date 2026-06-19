#include "enemy.h"


Enemy::Enemy(char* name, int maxHealth, int attack, int defense, int perception, Fighter::FightAction prefAction, bool isBoss, uint8_t matrixBuf[64], uint8_t routineBuf[6]):
  Fighter(name, maxHealth, attack, defense, perception),
  isBoss(isBoss), prefAction(prefAction){
    matrix = matrixBuf;
    routine = routineBuf;
  }

  bool hideIntent = false;

void Enemy::startAction(int a, Fighter &target){
  setPrepState();

  int action = a;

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

    case special:
      specialAction(target);
      break;

    default:
      break;
  }
}

int Enemy::nextRoutine(){
  int x = 0;
  // attack --> attack --> curse --> attack --> prepare --> curse --> attack
  x = routine[routine_index];
  routine_index++;

  if(routine_index == 6){
    routine_index = 0;
  }

  return x;
}

// Boss Curse
void Enemy::specialAction(Fighter &target){
  int curseMod = 2;

  target.attack -= curseMod;
  target.defense -= curseMod;
  target.perception -= curseMod;
};


void Enemy::decideIntent(Fighter player){

  intent = generateRealIntent(player);

  // Don't generate fake intent if enemy uses special ability (Currently only applied for boss)
  if(intent != special){
    // Chance to show additional fake intent
    int hideChance= 0; // base chance (0 diff) at 50%
    int diff = perception - player.perception; 
    int increment = 3;
    int r = random(100);

    // Calculate chance to hide intent based on perception difference of player and enemy
    hideChance += diff * increment;

    // Clamp to min and max chance 
    hideChance = constrain(hideChance, 0, 80);

    if(r < hideChance){
      hideIntent = true;
      fakeIntent = generateFakeIntent();
    }else{
      hideIntent = false;
    }
  }

}

int Enemy::generateFakeIntent(){
  int pool[2]; 
  int j = 0;

  for (int i = 0; i < 3; i++) { 
    if (i != intent) {
      pool[j++] = i;
    }
  }

  return pool[random(j)]; 
}


int Enemy::generateRealIntent(Fighter player){

  if(isBoss){
    // return routine for boss
    return nextRoutine();
  }else{

    int attackWeight = 100;
    int defendWeight = 50;
    int prepareWeight = 100;

    int weights_size = 3;

    switch (prefAction) {

    case Fighter::attacking:
      attackWeight += 50;
      break;

    case Fighter::defending:
      defendWeight += 50;
      break;

    case Fighter::preparing:
      prepareWeight += 50;
      break;

    default:
      break;
  }

// Situational rules
  if(health < maxHealth / 2){
    defendWeight += 100;
  }

// Prevent preparing twice + guarantee to attack if health not critical
  if(actionState == Fighter::preparing){
    prepareWeight = 0;
    
    if(health > player.attack){ // TODO: change fighter to work with getter 
      defendWeight = 0;
    }
  }

  if(actionState == Fighter::defending){
    defendWeight = 0;
  }

  if(actionState == Fighter::attacking){
    attackWeight = 0;
  }

  int weights [] = {
  attackWeight,
  defendWeight,
  prepareWeight
  };

  return(getWeightedRandom(weights, weights_size));
  }
}

int Enemy::getWeightedRandom(int* weights, int size){
  int totalWeight = 0;

  for(int i = 0; i < size; i++){
    totalWeight += weights[i];
  }

  int prob = random(totalWeight);
  int runningTotal = 0;

  for(int i = 0; i < size; i++){
    runningTotal+= weights[i];

    if(prob < runningTotal) return i;
  }
}

void Enemy::reinitialise(){
  isBoss = false;
  routine_index = 0;
};