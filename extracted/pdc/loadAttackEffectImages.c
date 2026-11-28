// loadAttackEffectImages @ 00076ebc

void loadAttackEffectImages(void)

{
  int iVar1;
  int param2;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char acStack_5c [64];
  int local_1c;
  
  piVar5 = *(int **)(DAT_00076f4c + 0x76ec6);
  local_1c = *piVar5;
  iVar1 = getWeaponEffectDataIndex();
  if (-1 < iVar1) {
    memset(acStack_5c,0,0x40);
    iVar8 = 0;
    iVar2 = *(int *)(DAT_00076f50 + 0x76eec);
    do {
      iVar3 = (int)*(short *)(iVar1 * 0x52 + iVar2 + iVar8);
      if (iVar3 < 0) break;
      iVar7 = 0;
      iVar4 = *(int *)(DAT_00076f54 + 0x76f02);
      do {
        param2 = *(int *)(iVar3 * 0x20 + iVar4 + iVar7);
        if (param2 < 0) break;
        iVar6 = *(int *)(DAT_00076f58 + 0x76f16);
        if (*(int *)(param2 * 4 + iVar6) == 0) {
          sprintf(acStack_5c,(char *)(DAT_00076f5c + 0x76f24),param2);
          createImage(param2 * 4 + iVar6,acStack_5c);
        }
        iVar7 = iVar7 + 4;
      } while (iVar7 != 0x20);
      iVar8 = iVar8 + 2;
    } while (iVar8 != 0x52);
  }
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

