// getSkillDetailDataValue @ 0006757c

int getSkillDetailDataValue(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  cVar1 = *(char *)(*(int *)(DAT_000675e4 + 0x67588) + param_1 * 0x1a);
  if (cVar1 == '\0') {
    iVar2 = getActiveSkillDetailDataIndex();
    if (iVar2 < 0) {
      return 0;
    }
    iVar2 = *(int *)(DAT_000675e8 + 0x675aa) + iVar2 * 0xe;
    iVar3 = (int)*(short *)(iVar2 + 6);
    iVar2 = (int)*(short *)(iVar2 + 8);
  }
  else {
    if (cVar1 != '\x01') {
      return 0;
    }
    iVar2 = getPassiveSkillDetailDataIndex();
    if (iVar2 < 0) {
      return 0;
    }
    iVar2 = *(int *)(DAT_000675ec + 0x675cc) + iVar2 * 5;
    iVar3 = (int)*(char *)(iVar2 + 1);
    iVar2 = (int)*(char *)(iVar2 + 2);
  }
  return param_2 * iVar3 + iVar2;
}

