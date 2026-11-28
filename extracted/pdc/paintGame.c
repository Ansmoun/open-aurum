// paintGame @ 000330e4

void paintGame(void)

{
  paintGame2();
  if (**(char **)(DAT_00033100 + 0x330f0) != '\0') {
    **(char **)(DAT_00033100 + 0x330f0) = '\0';
    spawnMyUnit();
  }
  return;
}

