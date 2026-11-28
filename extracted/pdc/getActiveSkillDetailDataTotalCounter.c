// getActiveSkillDetailDataTotalCounter @ 0006772c

int getActiveSkillDetailDataTotalCounter(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  cVar1 = *(char *)(*(int *)(DAT_000677ac + 0x67738) + param_1 * 0x1a + 4);
  iVar3 = 0;
  if (cVar1 != '\0') {
    iVar3 = 0;
    if (((((char)*(undefined2 *)(param_1 * 0x1a + *(int *)(DAT_000677ac + 0x67738)) != '\x01') &&
         (iVar2 = getActiveSkillDetailDataIndex(), -1 < iVar2)) &&
        (iVar3 = *(int *)(DAT_000677b0 + 0x67760) + iVar2 * 0xe,
        iVar3 = param_2 * *(short *)(iVar3 + 10) + (int)*(short *)(iVar3 + 0xc), cVar1 == '\x01'))
       && (iVar2 = (int)*(char *)(*(int *)(DAT_000677b4 + 0x67778) + 0x4e), 0 < iVar2)) {
      iVar2 = getSkillDetailDataValue
                        (0x4e,iVar2 + *(char *)(*(int *)(DAT_000677b8 + 0x6778c) + 0x4e));
      iVar2 = __divsi3(iVar3 * iVar2,0xffffff9c);
      iVar3 = iVar3 + iVar2;
    }
  }
  return iVar3;
}

