// updateGame2 @ 00032d0c

void updateGame2(void)

{
  runNetwork();
  runSound();
  runVib();
  updateScreenEffect();
  if (**(int **)(DAT_00032d3c + 0x32d24) == 2) {
    updateGamePlaying();
  }
  else if (**(int **)(DAT_00032d3c + 0x32d24) == 3) {
    updateLoad();
  }
  return;
}

