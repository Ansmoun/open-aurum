// loadBaseImg @ 00070288

void loadBaseImg(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int param2;
  int iVar4;
  char *param1;
  char acStack_9c [128];
  int local_1c;
  
  iVar4 = DAT_00070334;
  iVar3 = DAT_0007032c + 0x70294;
  piVar1 = *(int **)(iVar3 + DAT_00070330);
  local_1c = *piVar1;
  param2 = 0;
  memset(acStack_9c,0,0x80);
  do {
    piVar2 = (int *)(param2 * 4 + *(int *)(iVar3 + DAT_00070338));
    if (*piVar2 == 0) {
      sprintf(acStack_9c,(char *)(iVar4 + 0x702ac),param2);
      createImage(piVar2,acStack_9c);
    }
    param2 = param2 + 1;
  } while (param2 != 0x32);
  iVar4 = 0;
  param1 = (char *)(DAT_0007033c + 0x702d8);
  do {
    piVar2 = (int *)(iVar4 * 4 + *(int *)(iVar3 + DAT_00070340));
    if (*piVar2 == 0) {
      sprintf(acStack_9c,param1,iVar4);
      createImage(piVar2,acStack_9c);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 != 4);
  createImage(*(undefined4 *)(iVar3 + DAT_00070344),DAT_00070348 + 0x70306);
  createImage(*(undefined4 *)(iVar3 + DAT_0007034c),DAT_00070350 + 0x70312);
  loadAllParticleImages();
  if (local_1c != *piVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

