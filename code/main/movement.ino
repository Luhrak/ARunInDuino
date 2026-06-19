inputs getJoystickInput(){
  // Loops until there is a joystick input thats not none and returns it 
  inputs input = none;

    xAxis = analogRead(A1);
    yAxis = analogRead(A0);

    // Step navigation --> only allow input if joystick reset before 
    if (abs(xAxis - baseX) <= 50 && abs(yAxis - baseY) <= 50) {
        isJoystickReset = true;
    }

    if(isJoystickReset){

      if (yAxis > 1000) {
        input = select;
        isJoystickReset = false;
      }
      else if(xAxis > leftThreshold){
        input = left;
        isJoystickReset = false;
      }
      else if(xAxis < rightThreshold){
        input = right;
        isJoystickReset = false;
      }
      else if(yAxis > upThreshold){
        input = up;
        isJoystickReset = false;
      }
      else if(yAxis < downThreshold){
        input = down;
        isJoystickReset = false;
      }
    }
    delay(50);
  
  return input; 
}

void movePlayer(int pos){

  // BOUNDS CHECK
  if(pos < 0 || pos >= fieldSize){
    return;
  }

  switch(field[pos]){
    case 0:
      player.position = pos;
      reduceSteps();
      displayField();
      onStepsDepleted();
      
      break;

    case 1:
      break;

    case 2:
      player.position = pos;
      reduceSteps();
      changeGameState(fighting);
      break;

    case 3:
      player.position = pos;
      reduceSteps();
      changeGameState(looting);
      break;

    default:
      break;
  }
}

/*########## Player Stat Updating ##########*/

void reduceSteps(){
  stepCounter++;
  if (stepCounter == stepsPerProgress) {
    stepCounter = 0;
    progressCurrent++;
  }
}

// TODO: Rewrite
void onStepsDepleted(){
  static int buffer = 3;

  if(progressCurrent > 15){
    buffer--;
    if(buffer <= 0){
      buffer = 3; 
      activeEnemy = boss;
      changeGameState(fighting);
    }
  }
}