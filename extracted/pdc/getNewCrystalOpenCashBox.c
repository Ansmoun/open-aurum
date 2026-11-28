// getNewCrystalOpenCashBox @ 00074d9c

int getNewCrystalOpenCashBox(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_28 [5];
  
  piVar3 = local_28;
  local_28[0] = *(int *)(DAT_00074dec + 0x74de0);
  local_28[1] = *(undefined4 *)(DAT_00074dec + 0x74de4);
  local_28[2] = *(undefined4 *)(DAT_00074dec + 0x74de8);
  local_28[3] = *(undefined4 *)((int)&DAT_00074dec + DAT_00074dec);
  iVar5 = 4;
  iVar1 = getRandom(8);
  iVar4 = 100;
  do {
    iVar6 = *piVar3;
    piVar3 = piVar3 + 1;
    __divsi3(iVar6 * 100,iVar4);
    iVar2 = decideRunByRandomRate();
    if (iVar2 != 0) break;
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 - iVar6;
  } while (iVar5 != 8);
  return iVar5 + iVar1 * 7 + DAT_00074df0;
}

