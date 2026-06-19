void prepareEnemyTurn(){
  activeEnemy.decideIntent(player);
  displayEnemy();
}

void startActionPhase(int &action){
  // Turn order 
  // Defending takes priority, else player starts

  if(activeEnemy.actionState == Fighter::defending){
    activeEnemy.startAction(activeEnemy.intent, player);
    player.startAction(selectedOption, activeEnemy);

  }else{
    player.startAction(selectedOption, activeEnemy);

    if(activeEnemy.health > 0){
      Serial.println("Enemy is alive");
      activeEnemy.startAction(activeEnemy.intent, player);
    }else{
      Serial.println("Enemy is dead, skip turn");
    }
  }

  // Decide next action based on outcome of turn
  if(activeEnemy.health <= 0){
    onEnemyDeath();
    action = 0;
  }else if(player.getHealth() <= 0){
    onPlayerDeath();
    action = 0;
  }else{
    prepareEnemyTurn();
  }
}

void getRandomEnemy() {
  int chance = 0;
  int r = random(100);
  
  if(progressCurrent < 3){
    chance = 0;
  }else if(progressCurrent <= 6){
    chance = 20;
  }else if(progressCurrent <= 9){
    chance = 50;
  }else if(progressCurrent <= 12){
    chance = 70;
  }else if(progressCurrent > 12){
    chance = 80;
  }

  Serial.print("Chance for high enemy: ");
  Serial.print(chance);
  Serial.print(" | r: ");
  Serial.println(r);

  if(r > chance){
    activeEnemy = enemies[random(0,3)];
  }else{
    activeEnemy = enemies[random(3,6)];
  }
}

void onEnemyDeath(){
  // trigger death sound/animation?
  if(activeEnemy.isBoss){
    changeGameState(menuscreen);
  }else{
    changeGameState(looting);
  }
}

void onPlayerDeath(){
  Serial.println("Player died");
  changeGameState(endscreen);
}
