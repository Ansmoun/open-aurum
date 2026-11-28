// runVib @ 00070cbc

void runVib(void)

{
  char *pcVar1;
  
  pcVar1 = *(char **)(DAT_00070cf8 + 0x70cc4);
  if ((*pcVar1 != '\0') && ('\0' < **(char **)(DAT_00070cfc + 0x70cd0))) {
    if (**(int **)(DAT_00070d00 + 0x70ce0) == 0) {
      stopVib();
    }
    else {
      JNI_StartVibrator();
    }
    *pcVar1 = '\0';
  }
  return;
}

