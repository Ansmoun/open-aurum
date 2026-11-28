// loadSkillIconImgs @ 000705f4

void loadSkillIconImgs(void)

{
  char *param0;
  int *piVar1;
  int param2;
  char *param1;
  
  param2 = 0;
  param1 = (char *)(DAT_0007062c + 0x705fe);
  do {
    piVar1 = (int *)(param2 * 4 + *(int *)(DAT_00070630 + 0x70604));
    if (*piVar1 == 0) {
      param0 = *(char **)(DAT_00070634 + 0x70616);
      sprintf(param0,param1,param2);
      createImage(piVar1,param0);
    }
    param2 = param2 + 1;
  } while (param2 != 3);
  return;
}

