/*########## LED Matrix ##########*/
void displayField(){
  // Generates 8x8 view around player for led matrix 

  int center = 28;  // visual player position on 8x8 display --> center of 7x7

  int startRow = player.position / fieldRows - 3;
  int startCol = player.position % fieldCols - 4;

  for(int row = 0; row < 8; row++){
    for(int col = 0; col < 8; col++){

      int fieldRow = startRow + row;
      int fieldCol = startCol + col;

      int outputIndex = row * 8 + col;

      // If outside world → treat as wall
      if(fieldRow < 0 || fieldRow >= fieldRows || fieldCol < 0 || fieldCol >= fieldCols){
        output[outputIndex] = wallColor;
      }
      else{
        int fieldIndex = fieldRow * fieldCols + fieldCol;

        switch(field[fieldIndex]){
          case 0:
            output[outputIndex] = 0xff; 
            break;

          case 1:
            output[outputIndex] = wallColor;
            break;

          case 2:
            output[outputIndex] = enemyColor;
            break;

          case 3:
            output[outputIndex] = itemColor;
            break;

          default:
            output[outputIndex] = 0xff; 
            break;
        }
      }
    }
  }

  drawUIBar();
  // Draw player in center
  output[center] = playerColor;

  matrix.displayFrames(output, 1000, true, 1);
}

void displayEnemy(){
  int startCell = 56;

  uint8_t frameBuffer[64] = {0}; // Technique used in low level hardware to store frame's pixel info
  //NOTE: ^ usually hardware mapped memory
  memcpy(frameBuffer, activeEnemy.matrix, 64);

  for(int i = 0; i < 8; i++){
    if((float)activeEnemy.health / (float)activeEnemy.maxHealth < i * 0.125f){
      frameBuffer[startCell + i] = enemyHealthEmptyColor;
    }else{
      frameBuffer[startCell + i] = enemyHealthColor;
    }
  }
  matrix.displayFrames(frameBuffer, 10000, true, 1);
}

void drawUIBar() {
  // Overlays the UI bar onto the existing view of the led matrix 

  int progress = 15; 
  uint8_t currentColor = progressBarColor;
  int step = 8;

  for(int row = 0; row < step; row++){
    if (progress < progressCurrent) {
      currentColor = progressBarEmptyColor;
    }
    progress--;

    int index = row * step;     // col = 0
    output[index] = currentColor;
  }

  for(int col = 0; col < step; col++){
    if (progress < progressCurrent) {
      currentColor = progressBarEmptyColor;
    }
    progress--;

    int index = 7 * step + col;  // row = 7
    output[index] = currentColor;
  }
}

inline char* selectIndicator_player(int action){
  return (selectedOption == action) ? ">" : " ";
}

inline char* selectIndicator_enemy(int action){
  if(activeEnemy.hideIntent){
    if(activeEnemy.intent == action || activeEnemy.fakeIntent == action){
      return "?";
    }else{
      return " ";
    }
  }else{
    return (activeEnemy.intent == action) ? "<" : " ";
  }
}

/*########## OLED Display ##########*/
void drawOledUi(){
  // Writes all infos to the OLED Display

  u8g2.clearBuffer();	// clear the internal memory
  
  // Draw Stat Icons 
  if (gameState == moving || gameState == looting || gameState == fighting) {
    u8g2.setFont(u8g2_font_open_iconic_human_1x_t);
    u8g2.drawGlyph(0,25,0x0042); // Health
    u8g2.drawGlyph(0,37,0x0041); // Attack
    u8g2.drawGlyph(0,61,0x0040); // Perception
    u8g2.setFont(u8g2_font_open_iconic_app_1x_t);
    u8g2.drawGlyph(0,49,0x0047); // Defense  
  }
  
  u8g2.setFont(u8g2_font_6x13_mf);	// Fonts: https://github.com/olikraus/u8g2/wiki/fntlistall

  Item selected = player.inventory.getDiffAfterEquip(currentItemOptions[selectedOption]);
  char toggleChar = ' ';

  switch (gameState) {
    case moving: 
      printTextDisplay(0,10, "STATS     ITEMS");
      if(itemPage == 0) {
        printTextDisplay(12,25, "%s      %s", formatIntTwoDigits(player.getHealth()), player.inventory.mainhand.getName());
        printTextDisplay(12,37, "%s      %s", formatIntTwoDigits(player.getAttack()), player.inventory.offhand.getName());
        printTextDisplay(12,49, "%s      %s", formatIntTwoDigits(player.getDefense()), player.inventory.helmet.getName());
      } else {
        printTextDisplay(12,25, "%s      %s", formatIntTwoDigits(player.getHealth()), player.inventory.chest.getName());
        printTextDisplay(12,37, "%s      %s", formatIntTwoDigits(player.getAttack()), player.inventory.boots.getName());
        printTextDisplay(12,49, "%s      %s", formatIntTwoDigits(player.getDefense()), player.inventory.trinket.getName());
      }
      printTextDisplay(12,61, "%s          pg.%d/2", formatIntTwoDigits(player.getPerception()), itemPage+1);
      break;

    case looting:
      
      printTextDisplay(0,10, "STATS     SELECT");
      printTextDisplay(12,25, "%s %s %s %s", formatIntTwoDigits(player.getHealth()), formatDigitPlusMinus(selected.health), selectIndicator_player(0), currentItemOptions[0].getName());
      printTextDisplay(12,37, "%s %s %s %s", formatIntTwoDigits(player.getAttack()), formatDigitPlusMinus(selected.attack), selectIndicator_player(1), currentItemOptions[1].getName());
      printTextDisplay(12,49, "%s %s %s %s", formatIntTwoDigits(player.getDefense()), formatDigitPlusMinus(selected.defense), selectIndicator_player(2), currentItemOptions[2].getName());
      printTextDisplay(12,61, "%s %s %s %s", formatIntTwoDigits(player.getPerception()), formatDigitPlusMinus(selected.perception), selectIndicator_player(3), currentItemOptions[3].getName());
      break; 

    case fighting: 
      if(activeEnemy.isBoss){
        printTextDisplay(0,10, "STATS     SELECT");
        printTextDisplay(12,25, "%s %s %s Attack  %s", formatIntTwoDigits(player.getHealth()), "  ",  selectIndicator_player(0), selectIndicator_enemy(0) );
        printTextDisplay(12,37, "%s %s %s Defend  %s", formatIntTwoDigits(player.getAttack()), "  ",  selectIndicator_player(1), selectIndicator_enemy(1));
        printTextDisplay(12,49, "%s %s %s Prepare %s", formatIntTwoDigits(player.getDefense()), "  ", selectIndicator_player(2), selectIndicator_enemy(2));
        printTextDisplay(12,61, "%s %s    Curse   %s", formatIntTwoDigits(player.getPerception()), "  ",  selectIndicator_enemy(3));
      }else{
        printTextDisplay(0,10, "STATS     SELECT");
        printTextDisplay(12,25, "%s %s %s Attack  %s", formatIntTwoDigits(player.getHealth()), "  ", selectIndicator_player(0), selectIndicator_enemy(0) );
        printTextDisplay(12,37, "%s %s %s Defend  %s", formatIntTwoDigits(player.getAttack()), "  ", selectIndicator_player(1), selectIndicator_enemy(1));
        printTextDisplay(12,49, "%s %s %s Prepare %s", formatIntTwoDigits(player.getDefense()), "  ", selectIndicator_player(2), selectIndicator_enemy(2));
        printTextDisplay(12,61, "%s %s", formatIntTwoDigits(player.getPerception()), "  ");
      }

      break;

    case endscreen:

      printTextDisplay(30,10, "  GAME OVER"     );
      printTextDisplay(30,25, "%s   Retry"   , selectIndicator_player(0));
      printTextDisplay(30,37, "%s Main Menu" , selectIndicator_player(1));
      break;

    case menuscreen:
      if (muted) {
        toggleChar = 'X';
      }
      Serial.print(muted);
      Serial.print(toggleChar);

      printTextDisplay(30,10, "A RUN IN DUINO"     );
      printTextDisplay(30,25, "%s   Start"   , selectIndicator_player(0));
      printTextDisplay(30,37, "%s  Mute [%c]" , selectIndicator_player(1), toggleChar);
      break;  
    
    default: 
      printTextDisplay(0,10, "STATS INVAL GAMESTATE");
      printTextDisplay(12,25, "%s", formatIntTwoDigits(player.getHealth()));
      printTextDisplay(12,37, "%s", formatIntTwoDigits(player.getAttack()));
      printTextDisplay(12,49, "%s", formatIntTwoDigits(player.getDefense()));
      printTextDisplay(12,61, "%s", formatIntTwoDigits(player.getPerception()));
      break; 
  }

  u8g2.sendBuffer(); // transfer internal memory to the display
}

char* formatIntTwoDigits(int integer) {
    static char formattedInteger[3];

    if (integer <= 0) {
        formattedInteger[0] = '0';
        formattedInteger[1] = '0';
    } else if (integer < 10) {
        formattedInteger[0] = '0';
        formattedInteger[1] = '0' + integer;
    } else if (integer > 99) {
        formattedInteger[0] = '9';
        formattedInteger[1] = '9';
    } else {
        formattedInteger[0] = '0' + (integer / 10);
        formattedInteger[1] = '0' + (integer % 10);
    }

    formattedInteger[2] = '\0';
    return formattedInteger;
}

char* formatDigitPlusMinus(int integer) {

  if (integer > 9) return;


  // Allocate memory for 3 characters: 2 digits + null terminator
  static char formattedInteger[3];

  if (integer < 0) {
    integer = integer*-1;
    formattedInteger[0] = '-'; 
    formattedInteger[1] = '0' + integer; 
  } else if (integer == 0) {
    formattedInteger[0] = ' '; 
    formattedInteger[1] = ' ';
  } else {
    formattedInteger[0] = '+';
    formattedInteger[1] = '0' + integer;  
  }
  // Null-terminate the string, important in c++ so function that work with strings know when the string ends
  formattedInteger[2] = '\0';
  return formattedInteger; 
}

template <typename... Args> // Declares that the function takes variable ammout of any datatype
void printTextDisplay(int x, int y, char* text, Args... args) {
  // Helper function to write a joined string the oled display 
  
  if (!text) return;
  char buffer[32];
  sprintf(buffer, text, args...);
  u8g2.drawStr(x,y,buffer);
}