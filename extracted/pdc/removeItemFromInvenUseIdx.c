// removeItemFromInvenUseIdx @ 00072f88

undefined8 removeItemFromInvenUseIdx(int param_1,short param_2,int param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  short *psVar6;
  
  if ((param_3 < 0) || (param_1 < 0)) {
    uVar4 = 0;
    goto LAB_0007300a;
  }
  iVar3 = getItemInvenType();
  if (iVar3 == 1) {
    piVar5 = (int *)(DAT_00073014 + 0x72fb8);
  }
  else if (iVar3 == 2) {
    piVar5 = (int *)(DAT_00073010 + 0x72fb2);
  }
  else {
    if (iVar3 != 0) {
      uVar4 = 0;
      goto LAB_0007300a;
    }
    piVar5 = (int *)(DAT_0007300c + 0x72fac);
  }
  psVar6 = (short *)(*piVar5 + param_3 * 0x6a);
  sVar2 = *psVar6;
  uVar4 = 0;
  if (sVar2 != param_1) goto LAB_0007300a;
  if (*(char *)(*(int *)(DAT_00073018 + 0x72fd2) + param_1 * 9 + 5) == '\0') {
    sVar1 = psVar6[1];
    psVar6[1] = sVar1 - param_2;
    if ((short)(sVar1 - param_2) < 1) {
      psVar6[1] = 0;
      goto LAB_00072ff2;
    }
  }
  else {
LAB_00072ff2:
    removeCopyItem(param_1,param_3);
  }
  resetSlotSumItemId((int)sVar2);
  uVar4 = 1;
LAB_0007300a:
  return CONCAT44(param_1,uVar4);
}

