// makeSkillEffect @ 00066cd0

void makeSkillEffect(char *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = (int)param_1[0x98];
  iVar1 = getMultiObjectCount(iVar6);
  iVar2 = getMovingSkillIndex(iVar6);
  iVar3 = (int)*(short *)(*(int *)(DAT_00066d74 + 0x66cf2) + iVar6 * 0x1a + 8);
  if (-1 < iVar3) {
    play(iVar3,0);
  }
  iVar3 = 0;
  while( true ) {
    if (iVar1 <= iVar3) {
      return;
    }
    uVar4 = getDivideDirection((int)param_1[0x97],iVar1,iVar3);
    iVar5 = createSkillObject((int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),uVar4,
                              iVar6,(int)*param_1,
                              (int)*(short *)(iVar6 * 0x12 + *(int *)(DAT_00066d78 + 0x66d38)));
    if (iVar5 == 0) break;
    *(char *)(iVar5 + 0xd) = (char)iVar3;
    if ((-1 < iVar2) && (*(char *)(*(int *)(DAT_00066d7c + 0x66d58) + iVar2 * 5 + 3) == '\x02')) {
      setBoomerangInitPos(iVar5,uVar4);
    }
    iVar3 = iVar3 + 1;
  }
  return;
}

