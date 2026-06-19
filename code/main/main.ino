#include <Wire.h>
#include "fighter.h"
#include "player.h"
#include "enemy.h"

#include "grove_two_rgb_led_matrix.h" // LED Matrix 
GroveTwoRGBLedMatrixClass matrix;

#include <U8g2lib.h> // Oled Display 
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* clock=*/ SCL, /* data=*/ SDA, /* reset=*/ U8X8_PIN_NONE);  // High perception I2C


/*########## States ##########*/
enum GameState { moving, looting, fighting, endscreen, menuscreen };

GameState gameState;

const uint8_t fightSelectOptions = 3;
const uint8_t lootSelectOptions = 4;
const uint8_t gameOverSelectOptions = 2;
const uint8_t menuSelectOptions = 2;
int selectedOption = 0;

uint8_t itemPage = 0;

bool muted = false; 


/*########## Joystick ##########*/
uint16_t baseX;
uint16_t baseY;
uint16_t xAxis;
uint16_t yAxis;

const uint16_t threshold = 150;
uint16_t leftThreshold;
uint16_t rightThreshold;
uint16_t upThreshold;
uint16_t downThreshold;

bool isJoystickReset = true;
enum inputs { up, down, left, right, select, none };


/*########## Player ##########*/
uint8_t startingHealth = 20;
uint8_t startingAttack = 10;
uint8_t startingDefense = 10;
uint8_t startingPerception = 10;
Player player("player", startingHealth, startingAttack, startingDefense, startingPerception);


/*########## UI Bar ##########*/
uint8_t progressCurrent = 0;
uint8_t stepsPerProgress = 10;
uint8_t stepCounter = 0;


/*########## Playing Field ##########*/
const int fieldCols = 32;
const int fieldRows = 32;
const uint16_t fieldSize = fieldCols * fieldRows;   

const uint8_t outputSize = 64;
uint8_t output[outputSize];

static uint8_t field[fieldSize] = {
  1,1,0,0,1,0,0,1, 0,0,0,1,0,0,1,1, 0,0,1,0,1,0,0,0, 1,0,0,1,1,1,1,1,
  1,0,0,0,0,0,0,1, 0,0,0,1,0,0,0,0, 0,0,1,0,1,0,0,1, 0,0,1,0,0,0,0,1,
  0,0,0,1,1,0,0,0, 1,0,0,0,1,0,0,0, 0,1,0,0,0,0,0,1, 0,0,1,0,1,0,0,1,
  0,0,0,0,0,1,0,0, 1,0,1,0,0,0,1,1, 1,0,0,0,0,0,0,1, 0,1,0,0,0,0,0,0,
  1,0,0,0,0,1,0,0, 1,0,0,0,0,0,0,0, 0,0,1,0,1,0,0,1, 0,0,0,0,1,0,0,0,
  1,0,1,0,0,0,0,1, 1,1,1,1,0,0,0,1, 0,0,0,0,0,1,1,0, 0,0,0,0,1,1,0,1,
  0,1,0,0,0,1,0,0, 0,0,0,0,0,1,0,0, 0,1,0,1,0,0,0,0, 0,0,0,0,0,1,0,1,
  0,0,0,0,1,0,0,0, 0,0,0,0,0,0,0,0, 0,1,0,1,1,1,1,1, 0,1,0,0,0,0,0,0,
  1,0,0,0,1,0,0,0, 1,0,0,1,1,1,0,0, 0,1,0,1,0,0,0,0, 0,1,0,1,1,0,0,0,
  1,0,0,0,0,1,1,1, 0,0,1,0,0,0,0,1, 1,1,0,1,1,1,0,0, 1,0,0,0,0,1,1,0,
  1,1,1,1,0,0,0,0, 0,0,1,0,0,0,1,0, 0,0,0,1,0,0,1,0, 0,0,0,0,0,0,0,0,
  1,0,0,0,0,0,1,1, 1,0,0,1,0,0,0,0, 0,0,0,0,0,0,0,1, 0,0,0,1,1,0,0,1,
  0,0,0,1,1,1,1,0, 0,1,0,0,1,0,0,1, 1,1,1,0,1,1,0,0, 1,0,0,0,0,1,1,1,
  0,0,0,0,0,0,1,0, 0,1,0,0,0,0,0,0, 0,0,0,0,0,0,1,0, 0,0,0,0,1,0,0,0,
  1,1,1,0,0,0,0,0, 0,0,1,1,1,1,1,1, 0,1,0,0,1,0,1,1, 0,1,0,0,0,0,0,0,
  0,0,0,1,0,0,1,0, 0,0,0,0,0,0,0,0, 0,1,0,0,0,0,1,0, 0,1,0,0,1,0,0,0,
  0,0,0,0,1,0,0,1, 0,0,1,1,1,1,1,0, 0,1,1,0,0,0,0,0, 1,1,0,0,1,0,0,1,
  0,1,0,0,0,0,0,1, 0,1,0,0,0,0,0,1, 0,0,1,0,0,0,0,1, 0,0,0,0,1,0,0,1,
  0,0,0,1,0,0,0,1, 1,1,0,0,1,0,0,1, 1,1,1,1,1,1,0,1, 0,0,1,1,0,0,0,0,
  0,1,0,0,0,0,0,0, 0,1,0,0,0,0,0,1, 0,0,0,0,0,0,0,1, 0,0,0,0,0,0,1,0,
  0,1,0,0,1,1,1,0, 0,0,1,0,0,1,1,0, 0,0,0,1,0,0,0,0, 0,0,0,1,1,0,0,0,
  0,0,0,0,0,0,1,0, 0,0,0,0,0,0,0,0, 1,1,1,1,0,1,0,0, 1,0,0,0,0,1,1,1,
  1,1,1,0,1,0,0,1, 1,0,0,0,0,1,0,0, 0,0,0,1,0,1,1,1, 1,0,0,0,0,0,0,1,
  0,0,0,0,0,0,0,0, 0,0,0,1,1,1,0,0, 0,0,0,1,0,0,0,0, 0,0,1,1,1,0,0,0,
  1,1,1,1,0,0,1,1, 0,1,1,0,0,0,0,0, 0,1,1,1,0,0,0,0, 0,1,0,0,1,0,1,0,
  0,0,0,0,0,0,0,1, 0,1,0,0,0,1,0,1, 0,0,0,1,0,1,0,0, 0,0,0,0,1,0,0,1,
  0,0,1,1,1,0,0,1, 0,0,0,1,0,0,0,1, 1,0,0,0,0,1,0,0, 1,0,1,0,0,0,0,0,
  0,0,0,0,0,0,0,1, 0,0,1,1,1,0,0,0, 1,0,0,1,0,1,0,0, 1,0,0,0,0,0,0,0,
  1,0,0,0,1,1,1,0, 0,0,0,1,0,0,0,0, 1,0,1,0,0,0,0,0, 1,0,1,0,1,1,1,0,
  0,0,0,0,1,0,0,0, 0,0,0,1,0,0,0,1, 1,0,0,0,1,1,1,1, 0,0,0,0,1,0,0,0,
  0,1,0,0,0,0,0,0, 1,1,0,0,0,1,0,1, 0,0,0,1,0,0,0,0, 0,0,0,1,0,0,0,0,
  1,1,0,0,1,0,0,0, 1,1,1,0,0,0,0,1, 1,0,0,0,0,0,1,1, 1,0,0,1,0,0,1,1
};


/*########## Items ##########*/
Item empty = Item("empty", Item::Consumable, 0, 0, 0, 0);
Item currentItemOptions[lootSelectOptions] = {empty, empty, empty, empty};

const int totalUniqueItems = 41;
Item items[totalUniqueItems] = {
  //  Name (9 max),  Slot,             Hp,At,Df,Pe, Sum

  // Weapon slot - avg +4 
  Item("Sword",     Item::Mainhand,   0, 4, 0, 0), 
  Item("Lance",     Item::Mainhand,   0, 2, 2, 0), 
  Item("Bow",       Item::Mainhand,   0, 3, 0, 1), 
  Item("Hammer",    Item::Mainhand,   0, 3, 1, 0), 
  Item("Wand",      Item::Mainhand,   0, 1, 1, 2), 
  Item("Herosword", Item::Mainhand,   0, 5, 1, 1), // 7

  // Offhand slot - avg +2 
  Item("Shield",    Item::Offhand,    0,-1, 3, 0),
  Item("Buckler",   Item::Offhand,    0, 0, 2, 0),
  Item("Dagger",    Item::Offhand,    0, 2, 0, 0),
  Item("Gauntlet",  Item::Offhand,    0, 1, 1, 0),
  Item("Lantern",   Item::Offhand,    0, 0, 0, 2),
  Item("Cepter",    Item::Offhand,    0, 2, 1, 2), // 5
  
  // Helmet slot - avg +2 
  Item("Warpaint",  Item::Helmet,     0, 2, 0, 0),
  Item("Helmet",    Item::Helmet,     0, 0, 2, 0),
  Item("Magehat",   Item::Helmet,     0, 0, 0, 2),
  Item("Spikehelm", Item::Helmet,     0, 1, 1, 0),
  Item("Hood",      Item::Helmet,     0, 1, 0, 1),
  Item("Crown",     Item::Helmet,     0, 1, 1, 3), // 5
  
  // Chest slot - avg +2 
  Item("Platemail", Item::Chest,      0, 0, 3,-1),
  Item("Thornmail", Item::Chest,      0, 2, 1, 0),
  Item("Magerobe",  Item::Chest,      0, 1,-1, 2),
  Item("Cloak",     Item::Chest,      0, 2, 1,-1),
  Item("Tunic",     Item::Chest,      0, 1, 1, 1),
  Item("Bearhide",  Item::Chest,      0, 2, 3, 0), // 5

  // Boots slot - avg +2 
  Item("Ironboots", Item::Boots,      0, 0, 2, 0),
  Item("Greaves",   Item::Boots,      0, 1, 1, 0),
  Item("Legguards", Item::Boots,      0, 0, 1, 1),
  Item("Sprinters", Item::Boots,      0, 1, 0, 1),
  Item("Foot Wrap", Item::Boots,      0, 0, 0, 2),
  Item("Warboots",  Item::Boots,      0, 2, 2, 1), // 5

  // Trinket slot - avg +1 
  Item("Tooth",     Item::Trinket,    0, 1, 0, 0),
  Item("Ring",      Item::Trinket,    0, 0, 1, 0),
  Item("Monocle",   Item::Trinket,    0, 0, 0, 1),
  Item("Amulet",    Item::Trinket,    0, 1, 1, 1), // 3

  // Consumables - to regain health 
  Item("Potion",    Item::Consumable, 4, 0, 0, 0),
  Item("Potion",    Item::Consumable, 4, 0, 0, 0), 
  Item("Potion+",   Item::Consumable, 6, 0, 0, 0),
  Item("Bandage",   Item::Consumable, 9,-1,-1, 0),
  Item("Alcohol",   Item::Consumable, 2, 1, 0, 0),
  Item("Tea",       Item::Consumable, 2, 0, 1, 0),
  Item("Sugar",     Item::Consumable, 2, 0, 0, 1),
};


/*########## Colors ##########*/
const uint8_t wallColor = 0x68;
const uint8_t enemyColor = 0x00;
const uint8_t playerColor = 0x95;
const uint8_t itemColor = 0x1d;
const uint8_t enemyHealthColor = 0x00;
const uint8_t enemyHealthEmptyColor = 0xed;
const uint8_t progressBarColor = 0xdc;
const uint8_t progressBarEmptyColor = 0xec;


/*########## Sprites ##########*/
static const uint8_t logo_matrix[outputSize] = {
  0x00,0xff,0x00,0x00,0x95,0x95,0xff,0xff,
  0x00,0x00,0x00,0x00,0x95,0x95,0x95,0xff,
  0xff,0x00,0xff,0x00,0x95,0xff,0x95,0xff,
  0xff,0x00,0x00,0x00,0xfe,0xfe,0x95,0xff,
  0x68,0xff,0xff,0x00,0xfe,0xfe,0xff,0x00,
  0x1d,0xff,0xff,0xff,0xff,0x68,0x68,0xff,
  0xff,0xff,0x68,0x68,0xff,0xff,0xff,0x68,
  0x68,0xff,0x68,0x00,0xff,0x1d,0x68,0x68
};

static const uint8_t gameOver_matrix[outputSize] = {
  0xff,0xff,0xff,0x95,0x95,0xff,0xfe,0xfe, 
  0xff,0xff,0xff,0x95,0x95,0x95,0x95,0xfe, 
  0xff,0xff,0xff,0xff,0xfe,0x95,0x95,0xff, 
  0xff,0xff,0xff,0xfe,0xfe,0xfe,0x95,0x95, 
  0xfe,0xff,0xfe,0xfe,0xfe,0xff,0x95,0x95, 
  0xff,0xff,0xfe,0xff,0xff,0xff,0xff,0xff, 
  0xfe,0xff,0xff,0xff,0xfe,0xff,0xff,0xff, 
  0xff,0xfe,0xfe,0xff,0xff,0xff,0xff,0xff
};

static const uint8_t item_matrix[outputSize] = {
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0x1d,0xfe,0xfe,0x1d,0x14,0xff, 
  0xff,0xff,0x1d,0xff,0xff,0xff,0x14,0x14, 
  0xff,0x1d,0xff,0xff,0xff,0x14,0x14,0x14, 
  0x1d,0xfe,0xfe,0x1d,0x1d,0x14,0x14,0xff, 
  0x1d,0xfe,0xfe,0x1d,0x1d,0x14,0x14,0xff, 
  0x1d,0x1d,0x1d,0x1d,0x1d,0x14,0x14,0xff, 
  0x1d,0x1d,0x1d,0x1d,0x1d,0x14,0x14,0xff
};

static const uint8_t ghost_matrix[outputSize] = {
  0xff,0xff,0x00,0x00,0x00,0xff,0x00,0xff, 
  0xff,0x00,0xff,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0x00,0x00,0xff,0x00,0xff,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0xff,0x00,0x00,0x00,0xff,0xff,0x00, 
  0xff,0xff,0xff,0x00,0x00,0x00,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

static const uint8_t wolf_matrix[outputSize] = {
  0xff,0xff,0xff,0xff,0x00,0xff,0xff,0xff, 
  0xff,0xff,0xff,0x00,0x00,0xff,0xff,0xff, 
  0xff,0xff,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0x00,0x00,0xff,0x00,0x00,0x00, 
  0xff,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 
  0x00,0x00,0x00,0x00,0x00,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff 
};

static const uint8_t zombie_matrix[outputSize] = {
  0xff,0xff,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0xff,0x00,0x00,0xff,0x00,0xff, 
  0xff,0x00,0xff,0x00,0x00,0x00,0x00,0xff, 
  0xff,0x00,0x00,0x00,0xff,0x00,0x00,0xff, 
  0xff,0xff,0x00,0xff,0xff,0x00,0xff,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0x00,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff 
};

static const uint8_t slime_matrix[outputSize] = {
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0x00,0x00,0xff,0xff,0xff, 
  0xff,0xff,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0xff,0x00,0x00,0x00,0x00,0x00,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff 
};

static const uint8_t fae_matrix[outputSize] = {
  0xff,0x00,0x00,0xff,0xff,0x00,0x00,0xff, 
  0x00,0xff,0xff,0xff,0xff,0xff,0xff,0x00, 
  0xff,0x00,0x00,0xff,0xff,0x00,0x00,0xff, 
  0xff,0xff,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0xff,0x00,0x00,0xff,0x00,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0x00,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
};

static const uint8_t myconid_matrix[outputSize] = {
  0xff,0xff,0xff,0x00,0x00,0xff,0xff,0xff, 
  0xff,0xff,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0x00,0xff,0x00,0xff,0x00,0x00,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0x00,0xff, 
  0xff,0xff,0xff,0x00,0x00,0xff,0xff,0xff, 
  0xff,0xff,0x00,0x00,0x00,0x00,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
};

static const uint8_t boss_matrix[outputSize] = {
  0xff,0x00,0xff,0xff,0xff,0xff,0x00,0xff, 
  0x00,0xff,0xff,0xff,0xff,0xff,0xff,0x00, 
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 
  0xff,0x00,0xff,0x00,0x00,0xff,0x00,0xff, 
  0xff,0x00,0x00,0x00,0x00,0x00,0x00,0xff, 
  0xff,0xff,0x00,0xff,0xff,0x00,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff
};


/*########## Enemies ##########*/
const int totalUniqueEnemies = 6;
const uint8_t emptyRoutine[] = { 0, 0, 0, 0, 0, 0 };
const uint8_t bossRoutine[] = { Fighter::attacking, Fighter::preparing, Fighter::special, Fighter::preparing, Fighter::attacking, Fighter::special };

Enemy enemies[totalUniqueEnemies] = {
  //     Name,      Hp,At,Df,Pe,  PrefAction,         Boss, Matrix
  Enemy("Ghost",    28, 5,10,12,   Fighter::preparing, 0, ghost_matrix, emptyRoutine),
  Enemy("Wolf",     25, 6, 8, 5,   Fighter::attacking, 0, wolf_matrix, emptyRoutine),
  Enemy("Zombie",   35, 4,12, 1,   Fighter::defending, 0, zombie_matrix, emptyRoutine),
  // Todo: Adjust stats
  Enemy("Slime",    55, 8,10, 8,  Fighter::preparing, 0, slime_matrix, emptyRoutine),
  Enemy("Fae",      25,10, 8,22,  Fighter::attacking, 0, fae_matrix, emptyRoutine),
  Enemy("Myconid",  40, 6,12,12,  Fighter::defending, 0, myconid_matrix, emptyRoutine),
};

Enemy activeEnemy = 
  Enemy("Empty",     0, 0, 0, 0,  Fighter::attacking, 0, ghost_matrix, emptyRoutine);

Enemy boss = 
  Enemy("Boss",     65,11,20,20,  Fighter::attacking, 1, boss_matrix, bossRoutine);



/*########## Setup & Loop ##########*/
void setup(){
  Wire.begin();
  u8g2.begin();
  randomSeed(analogRead(A3));
  Serial.begin(9600);

  // Determine joystick thresholds based on first read value
  baseX = analogRead(A1);
  baseY = analogRead(A0);


  leftThreshold = baseX + threshold;    // >600
  rightThreshold = baseY - threshold;   // <400

  upThreshold = baseX + threshold;
  downThreshold = baseY - threshold;

  changeGameState(menuscreen);
  Serial.println("Game is setting up");
}

void loop(){
  switch(gameState){
    case moving:
      movement();
      break;
    
    case looting:
      loot();
      break;

    case fighting:
      fight();
      break;

    case endscreen:
      gameOver();
      break;
    
    case menuscreen:
      mainMenu();
      break;
      
    default: 
      movement();
      break;
  }
}


/*########## Loops based on state ##########*/
void movement(){
  switch(getJoystickInput()){
    case up:
      movePlayer(player.position - fieldCols);
      break;
    
    case down:
      movePlayer(player.position + fieldCols);
      break;

    case left:
      // Prevent teleporting to the next row when moving right and left on a line switch
      if(player.position % fieldCols != 0){
        movePlayer(player.position - 1);
      }
      break;

    case right:
      if((player.position + 1) % fieldCols != 0){
        movePlayer(player.position + 1);
      }
      break;

    case select:
      // !! DEBUG !!
      //spawnElements();

      ++itemPage&=1;
      drawOledUi();
      break;

    default: 
      break;
  }
}

void loot(){
  switch(getJoystickInput()){
    case up:
      selectedOption--;
      if (selectedOption < 0) {
        selectedOption = lootSelectOptions-1; 
      }
      drawOledUi();
      break;
    
    case down:
      selectedOption++;
      if (selectedOption > lootSelectOptions-1) {
        selectedOption = 0; 
      }
      drawOledUi();
      break;

    case select:
      if (selectedOption < lootSelectOptions-1) {

        Item selectedItem = currentItemOptions[selectedOption];

        player.setHealth(player.getHealth() + selectedItem.health);
        if(selectedItem.slot == Item::Consumable) {
          player.setAttack(player.attack + selectedItem.attack);
          player.setDefense(player.defense + selectedItem.defense);
          player.setPerception(player.perception + selectedItem.perception);
        }

        // Prevent the player from dying through items
        if (player.getHealth() == 0) {
          player.setHealth(1);
        }
        player.inventory.equipItem(selectedItem);
      }

      selectedOption = 0; 
      changeGameState(moving);
      field[player.position] = 0; // Remove element player interacts with on selection
      drawOledUi();
      break;

    default: 
      break;
  }
}

void fight(){
  switch(getJoystickInput()){
    case up:
      selectedOption--;
      if (selectedOption < 0) {
        selectedOption = fightSelectOptions-1; 
      }
      drawOledUi();
      break;
    
    case down:
      selectedOption++;
      if (selectedOption > fightSelectOptions-1) {
        selectedOption = 0; 
      }
      drawOledUi();
      break;

    case select:
      startActionPhase(selectedOption);
      drawOledUi();
      break;

    default: 
      break;
  }
}

void gameOver(){
  switch(getJoystickInput()){
    case up:
      selectedOption--;
      if (selectedOption < 0) {
        selectedOption = gameOverSelectOptions-1; 
      }
      drawOledUi();
      break;
    
    case down:
      selectedOption++;
      if (selectedOption > gameOverSelectOptions-1) {
        selectedOption = 0; 
      }
      drawOledUi();
      break;

    case select:
      if(selectedOption == 0){
        restart();
      }else if(selectedOption == 1){
        backToMenu();
      }
      drawOledUi();
      break;

    default: 
      break;
  }
}

void mainMenu(){
  switch(getJoystickInput()){
    case up:
      selectedOption--;
      if (selectedOption < 0) {
        selectedOption = menuSelectOptions-1; 
      }
      drawOledUi();
      break;
    
    case down:
      selectedOption++;
      if (selectedOption > menuSelectOptions-1) {
        selectedOption = 0; 
      }
      drawOledUi();
      break;

    case select:
      if(selectedOption == 0){
        restart();
      }else if(selectedOption == 1){
        muted = !muted;
      }
      drawOledUi();
      break;

    default: 
      break;
  }
}


/*########## Gamestate ##########*/
void changeGameState(GameState newGameState){
  gameState = newGameState;

  switch(newGameState){
    case moving:
      displayField();
      break;

    case looting:
      player.inventory.getRandomItems(items, totalUniqueItems, currentItemOptions);
      matrix.displayFrames(item_matrix, 10000, true, 1);
      break;

    case fighting:
      if(!activeEnemy.isBoss){
        getRandomEnemy();
      }

      prepareEnemyTurn();
      break;

    case endscreen:
      matrix.displayFrames(gameOver_matrix, 1000, true, 1);
      break;

    case menuscreen:
      matrix.displayFrames(logo_matrix, 10000, true, 1); // Cahnge to new main menu art 
      drawOledUi();
      break;

    default:
      break;
  }

  drawOledUi();
}

void restart(){
  player.reinitialise(startingHealth, startingAttack, startingDefense, startingPerception);
  activeEnemy.reinitialise();

  stepCounter = 0;
  progressCurrent = 0;
  clearField();
  spawnElements();

  changeGameState(moving);
}

void backToMenu(){
  changeGameState(menuscreen);
}