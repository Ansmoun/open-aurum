// loadOpenImgs @ 00070354

void loadOpenImgs(void)

{
  char *param0;
  int *piVar1;
  int param2;
  char *param1;
  
  param2 = 0;
  param1 = (char *)(DAT_0007038c + 0x7035e);
  do {
    piVar1 = (int *)(param2 * 4 + *(int *)(DAT_00070390 + 0x70364));
    if (*piVar1 == 0) {
      param0 = *(char **)(DAT_00070394 + 0x70376);
      sprintf(param0,param1,param2);
      createImage(piVar1,param0);
    }
    param2 = param2 + 1;
  } while (param2 != 7);
  return;
}

