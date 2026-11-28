// putItemToInven @ 00075178

int putItemToInven(int param_1,int param_2,undefined4 param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  undefined4 extraout_r1;
  undefined4 uVar4;
  int extraout_r1_00;
  int extraout_r1_01;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  char cVar10;
  int local_30;
  char local_2c;
  
  iVar8 = DAT_00075314 + 0x75184;
  iVar7 = 1;
  if (param_1 < 0) goto LAB_00075306;
  iVar2 = getItemInvenType();
  if (iVar2 == 1) {
    local_2c = **(char **)(iVar8 + DAT_00075324);
    cVar10 = **(char **)(iVar8 + DAT_00075328);
    iVar7 = DAT_0007532c;
  }
  else if (iVar2 == 2) {
    local_2c = **(char **)(iVar8 + DAT_00075330);
    cVar10 = **(char **)(iVar8 + DAT_00075334);
    iVar7 = DAT_00075338;
  }
  else {
    if (iVar2 != 0) goto LAB_00075306;
    local_2c = **(char **)(iVar8 + DAT_00075318);
    cVar10 = **(char **)(iVar8 + DAT_0007531c);
    iVar7 = DAT_00075320;
  }
  iVar6 = *(int *)(iVar8 + iVar7);
  iVar7 = checkFullInven(param_1,param_2);
  if (iVar7 != 2) goto LAB_00075306;
  if (param_1 == DAT_0007533c) {
    setAutoLootState(1);
  }
  if (*(char *)(*(int *)(iVar8 + DAT_00075340) + param_1 * 9 + 5) == '\0') {
LAB_00075214:
    iVar7 = itemCountPlusIdx(iVar6,(int)local_2c,param_1);
    psVar9 = (short *)(iVar6 + iVar7 * 0x6a);
    if (*psVar9 < 0) {
      setItem(psVar9,param_1,param_3);
      if (param_2 < 0x32) {
        psVar9[1] = (short)param_2;
        param_2 = 0;
      }
      else {
        psVar9[1] = 0x32;
        param_2 = (param_2 + -0x32) * 0x10000 >> 0x10;
      }
      cVar10 = cVar10 + '\x01';
LAB_00075274:
      if ((param_2 < 1) || (iVar7 == -1)) goto LAB_00075280;
      goto LAB_00075214;
    }
    uVar1 = psVar9[1];
    sVar5 = (short)(param_2 + (uint)uVar1);
    psVar9[1] = sVar5;
    if (0x31 < sVar5) {
      param_2 = (int)(((param_2 + (uint)uVar1 & 0xffff) - 0x32) * 0x10000) >> 0x10;
      psVar9[1] = 0x32;
      goto LAB_00075274;
    }
    param_2 = 0;
LAB_00075280:
    iVar7 = getItemTotalCount(iVar6,(int)cVar10,param_1);
    local_30 = iVar7;
    if (0 < param_2) {
      uVar4 = 0;
      if (iVar7 != 0) {
        checkQuestItemNum(param_1);
        uVar4 = extraout_r1;
      }
      resetSlotSumItemId(param_1,uVar4);
      iVar7 = 1;
      goto LAB_00075306;
    }
  }
  else {
    iVar3 = searchEmptyIdx(iVar6,(int)local_2c);
    iVar7 = 1;
    if (iVar3 < 0) goto LAB_00075306;
    cVar10 = cVar10 + '\x01';
    iVar6 = iVar6 + iVar3 * 0x6a;
    setItem(iVar6,param_1,param_3);
    local_30._0_2_ = (undefined2)param_2;
    *(undefined2 *)(iVar6 + 2) = (undefined2)local_30;
    iVar7 = extraout_r1_00;
    local_30 = param_2;
  }
  if (iVar2 == 1) {
    iVar2 = DAT_00075328;
LAB_000752ec:
    **(char **)(iVar8 + iVar2) = cVar10;
  }
  else {
    if (iVar2 == 2) {
      iVar2 = DAT_00075334;
      goto LAB_000752ec;
    }
    if (iVar2 == 0) {
      iVar2 = DAT_0007531c;
      goto LAB_000752ec;
    }
  }
  if (local_30 != 0) {
    checkQuestItemNum(param_1,local_30);
    iVar7 = extraout_r1_01;
  }
  resetSlotSumItemId(param_1,iVar7);
  iVar7 = 0;
LAB_00075306:
  return (int)(char)iVar7;
}

