// deleteGroupUnit @ 00059088

void deleteGroupUnit(int param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  
  for (cVar4 = '\0'; iVar6 = (int)cVar4,
      iVar6 < *(char *)(*(int *)(DAT_00059118 + 0x59102) + param_1); cVar4 = cVar4 + '\x01') {
    iVar3 = *(int *)(DAT_00059110 + 0x590a4);
    iVar5 = (param_1 * 0x28 + iVar6) * 4;
    if (*(short *)(*(int *)(iVar5 + iVar3) + 2) == param_2) {
      uVar1 = cPtO((int)*(short *)(*(int *)(iVar5 + iVar3) + 0x92));
      cVar4 = cVar4 + -1;
      uVar2 = cPtO((int)*(short *)(*(int *)(iVar5 + iVar3) + 0x94));
      removeUnitPosition(*(undefined4 *)(DAT_00059114 + 0x590dc),uVar1,uVar2,
                         (int)**(char **)(iVar5 + iVar3));
      removeUnitFromGroup(param_1,iVar6,1);
    }
  }
  return;
}

