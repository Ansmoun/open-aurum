// loadEmoticonImgs @ 00070504

void loadEmoticonImgs(void)

{
  char *param0;
  int *piVar1;
  int param2;
  char *param1;
  
  param2 = 0;
  param1 = (char *)(DAT_0007053c + 0x7050e);
  do {
    piVar1 = (int *)(param2 * 4 + *(int *)(DAT_00070540 + 0x70514));
    if (*piVar1 == 0) {
      param0 = *(char **)(DAT_00070544 + 0x70526);
      sprintf(param0,param1,param2);
      createImage(piVar1,param0);
    }
    param2 = param2 + 1;
  } while (param2 != 9);
  return;
}

