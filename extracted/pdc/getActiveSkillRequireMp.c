// getActiveSkillRequireMp @ 000675f0

int getActiveSkillRequireMp(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if ((*(char *)(*(int *)(DAT_00067664 + 0x675fc) + param_1 * 0x1a) != '\x01') &&
     (iVar1 = getActiveSkillDetailDataIndex(), -1 < iVar1)) {
    iVar3 = *(int *)(DAT_00067668 + 0x6761c) + iVar1 * 0xe;
    iVar3 = param_2 * *(short *)(iVar3 + 2) + (int)*(short *)(iVar3 + 4);
    iVar1 = (int)*(char *)(*(int *)(DAT_0006766c + 0x67630) + 0x4c);
    if (0 < iVar1) {
      iVar2 = (int)*(char *)(*(int *)(DAT_00067670 + 0x67644) + 0x4c);
      iVar1 = getSkillDetailDataValue(0x4c,iVar1 + iVar2,4,iVar2,param_4);
      iVar1 = __divsi3(iVar3 * iVar1,0xffffff9c);
      iVar3 = iVar3 + iVar1;
    }
  }
  return iVar3;
}

