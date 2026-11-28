// checkActivatedSkillBuff @ 000677ec

undefined1 checkActivatedSkillBuff(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined1 uVar4;
  
  cVar1 = *(char *)(*(int *)(DAT_00067834 + 0x677f8) + param_2 * 0x1a + 4);
  iVar3 = (int)cVar1;
  iVar2 = getUnitUseBuffIndex(iVar3);
  uVar4 = 0;
  if (cVar1 != '\0') {
    if (iVar3 == 1) {
      uVar4 = *(undefined1 *)(param_1 + iVar2 * 0xc + 0x160);
    }
    else {
      uVar4 = 0;
      if (iVar3 == 2) {
        uVar4 = *(undefined1 *)(param_1 + iVar2 * 0xc + 0xdc);
      }
    }
  }
  return uVar4;
}

