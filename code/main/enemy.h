#ifndef ENEMY_H
#define ENEMY_H

#include "fighter.h"

class Enemy : public Fighter{
  protected:
  int getWeightedRandom(int* weights, int size);
  int generateRealIntent(Fighter player);
  int generateFakeIntent();
  int routine_index = 0;

  public: 
    FightAction prefAction;
    FightAction intent;
    FightAction fakeIntent;
    bool hideIntent;
    bool isBoss;
    uint8_t* matrix;
    uint8_t* routine;
    
    

    Enemy(char* name, int maxHealth, int attack, int defense, int perception, Fighter::FightAction prefAction, bool isBoss, uint8_t src[64], uint8_t r_src[6]);
    
    void decideIntent(Fighter player);
    void startAction(int a, Fighter &target) override;
    void specialAction(Fighter &target) override;
    int  nextRoutine();
    void reinitialise();
};

#endif