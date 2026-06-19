inline int colOf(int i) { return i % fieldCols; }
inline int rowOf(int i) { return i / fieldRows; }


// Generate random spawns for items and enemies (Poisson-Disc Sampling)
void spawnElements() {

  const int totalAmount = 40;
  const int enemyAmount = 30;
  const int itemAmount = 10;
  const int radius = 1;

  int candidates[fieldSize];
  int candidateCount = 0;

  // Build list of empty cells
  for (int i = 0; i < fieldSize; i++) {
    if (field[i] == 0) {
      candidates[candidateCount++] = i;
    }
  }

  int placed = 0;
  bool playerSpawned = false;

  while (placed < totalAmount && candidateCount > 0) {

    int r = random(candidateCount);
    int spawn = candidates[r];

    if(playerSpawned){
      if(placed > enemyAmount){
        // Place item
        field[spawn] = 3;
      }else{
        // Place enemy
        field[spawn] = 2;
      }

      placed++;

    }else{
      // Set spawnpoint for player before setting any items or enemies
      player.position = spawn;
      playerSpawned = true;
    }

    int spawnCol = colOf(spawn);
    int spawnRow = rowOf(spawn);

    // Remove other candidates within radius of spawn to create minimum distance to next spawn
    for (int i = 0; i < candidateCount; ) {

      int col = colOf(candidates[i]);
      int row = rowOf(candidates[i]);

      if (abs(col - spawnCol) <= radius && abs(row - spawnRow) <= radius) {

        candidates[i] = candidates[candidateCount - 1];
        candidateCount--;

      } else {
        i++;
      }
    }
  }
}

void clearField(){
  for(uint8_t cell: field){
    if(cell != 1 || cell != 0){
      cell = 0;
    }
  }
}