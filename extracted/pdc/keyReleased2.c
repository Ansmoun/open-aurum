// keyReleased2 @ 00032b58

void keyReleased2(void)

{
  char *pcVar1;
  
  pcVar1 = *(char **)(DAT_00032b84 + 0x32b60);
  if (*pcVar1 != '\0') {
    if (**(int **)(DAT_00032b88 + 0x32b6c) == 2) {
      gamePlayingKeyReleased(**(undefined4 **)(DAT_00032b8c + 0x32b78));
    }
    *pcVar1 = '\0';
  }
  return;
}

