#ifndef FIGHTER_H
#define FIGHTER_H

#include <Arduino.h> // Required for constraint in player

// Base class for Enemy and Player, contains fight values
class Fighter {
  protected:
    int8_t prepMult;

  public:
    enum FightAction { attacking, defending, preparing, special };
    const char* name;
    int maxHealth, health, attack, defense, perception;
    FightAction actionState;
    bool isPrepared;

    

    Fighter(char* name, int maxHealth, int attack, int defense, int perception);
    
    virtual void startAction(int action, Fighter &target);
    void attackAction(Fighter &target);
    void defendAction();
    void prepareAction();
    virtual void specialAction(Fighter &target);
    void takeDamage(int damage);
    void setPrepState();

    virtual int8_t getHealth(void);
    virtual int8_t getAttack(void);
    virtual int8_t getDefense(void);
    virtual int8_t getPerception(void);
};

#endif