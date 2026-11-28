// updateSkillBuff @ 00067dd8

void updateSkillBuff(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0xc;
    iVar2 = iVar2 + 1;
    updateBuffStruct(param_1 + iVar1 + 0xdc);
  } while (iVar2 != 0xb);
  iVar1 = 0;
  iVar2 = param_1;
  do {
    if (*(char *)(iVar2 + 0x160) != '\0') {
      if (*(int *)(iVar2 + 0x164) == *(int *)(iVar2 + 0x168) + -1) {
        deletePet(iVar1);
      }
      updateBuffStruct(param_1 + iVar1 * 0xc + 0x160);
    }
    iVar1 = iVar1 + 1;
    iVar2 = iVar2 + 0xc;
  } while (iVar1 != 6);
  iVar2 = 0;
  do {
    iVar1 = iVar2 * 0xc;
    iVar2 = iVar2 + 1;
    updateBuffStruct(param_1 + iVar1 + 0x1a8);
  } while (iVar2 != 4);
  return;
}

