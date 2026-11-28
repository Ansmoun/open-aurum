// keyPressed2 @ 00032b20

void keyPressed2(void)

{
  if ((**(char **)(DAT_00032b4c + 0x32b28) != '\0') && (**(int **)(DAT_00032b50 + 0x32b36) == 2)) {
    gamePlayingKeyPressed(**(undefined4 **)(DAT_00032b54 + 0x32b42));
  }
  return;
}

