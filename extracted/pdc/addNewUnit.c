// addNewUnit @ 00056df8

int addNewUnit(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = getUnitFromPool();
  if (iVar2 != 0) {
    *(short *)(iVar2 + 0xa6) = (short)param_2;
    iVar4 = *(int *)(DAT_00056ea8 + 0x56e16);
    cVar1 = *(char *)(iVar4 + param_2);
    iVar3 = *(int *)(DAT_00056eac + 0x56e1e);
    *(int *)((param_2 * 0x28 + (int)cVar1) * 4 + iVar3) = iVar2;
    *(char *)(iVar4 + param_2) = cVar1 + '\x01';
    if (param_2 == 1) {
      setEnemyUnitType(iVar2,param_1,iVar3,iVar4,param_4);
      setMyStat(iVar2,1);
      iVar3 = getEnemyType(iVar2);
      if ((iVar3 == 4) || (iVar3 == 1)) {
        *(undefined1 *)(iVar2 + 0xc9) = 9;
        *(undefined4 *)(iVar2 + 0xcc) = 5;
        if (iVar3 == 4) {
          **(int **)(DAT_00056eb0 + 0x56e88) = iVar2;
          **(undefined2 **)(DAT_00056eb4 + 0x56e90) = 0x1e;
        }
      }
      *(undefined1 *)(iVar2 + 0xd9) = 0;
    }
    else if (param_2 == 2) {
      setNpcUnitType(iVar2,param_1);
    }
    else if (param_2 == 0) {
      setOurUnitType(iVar2,param_1);
      setMyStat(iVar2,0);
    }
  }
  return iVar2;
}

