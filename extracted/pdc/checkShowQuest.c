// checkShowQuest @ 00043db0

void checkShowQuest(int param_1)

{
  short *psVar1;
  undefined2 uVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined2 *puVar7;
  
  iVar5 = DAT_00043e48;
  iVar6 = DAT_00043e40 + 0x43dbc;
  puVar7 = *(undefined2 **)(iVar6 + DAT_00043e44);
  iVar4 = 0;
  *puVar7 = 0;
  do {
    psVar1 = (short *)(iVar4 * 8 + *(int *)(iVar6 + iVar5));
    if (*psVar1 == param_1) {
      *puVar7 = 1;
      **(undefined2 **)(iVar6 + DAT_00043e4c) = (short)iVar4;
      puVar7 = *(undefined2 **)(iVar6 + DAT_00043e54);
      uVar2 = *(undefined2 *)(psVar1[2] * 2 + *(int *)(iVar6 + DAT_00043e50));
      goto LAB_00043e30;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 != 0x49);
  psVar3 = *(short **)(iVar6 + DAT_00043e58);
  iVar5 = 0;
  psVar1 = psVar3;
  while (*psVar1 != param_1) {
    iVar5 = iVar5 + 1;
    psVar1 = psVar1 + 3;
    if (iVar5 == 0x26) {
      return;
    }
  }
  *puVar7 = 2;
  **(undefined2 **)(iVar6 + DAT_00043e4c) = (short)iVar5;
  iVar5 = searchItemFromInven((int)psVar3[iVar5 * 3 + 1]);
  puVar7 = *(undefined2 **)(iVar6 + DAT_00043e54);
  if (iVar5 == 0) {
    *puVar7 = 0;
    return;
  }
  uVar2 = *(undefined2 *)(iVar5 + 2);
LAB_00043e30:
  *puVar7 = uVar2;
  return;
}

