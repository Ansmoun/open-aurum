// resetSlotSum @ 000384cc

void resetSlotSum(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = DAT_00038528 + 0x384d8;
  iVar6 = *(int *)(iVar4 + DAT_0003852c) + param_1 * 10;
  if ((*(char *)(param_1 * 10 + *(int *)(iVar4 + DAT_0003852c)) == '\x03') ||
     (iVar5 = (int)*(short *)(iVar6 + 2), iVar5 < 0)) {
    *(undefined2 *)(iVar6 + 4) = 0;
  }
  else {
    iVar2 = getItemInvenType(iVar5);
    if (iVar2 == 1) {
      uVar3 = *(undefined4 *)(iVar4 + DAT_00038538);
      iVar2 = DAT_0003853c;
    }
    else if (iVar2 == 2) {
      uVar3 = *(undefined4 *)(iVar4 + DAT_00038540);
      iVar2 = DAT_00038544;
    }
    else {
      if (iVar2 != 0) {
        return;
      }
      uVar3 = *(undefined4 *)(iVar4 + DAT_00038530);
      iVar2 = DAT_00038534;
    }
    uVar1 = getItemTotalCount(uVar3,(int)**(char **)(iVar4 + iVar2),iVar5);
    *(undefined2 *)(iVar6 + 4) = uVar1;
  }
  return;
}

