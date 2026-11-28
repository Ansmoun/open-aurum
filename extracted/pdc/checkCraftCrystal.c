// checkCraftCrystal @ 0003834c

void checkCraftCrystal(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  
  iVar5 = 0;
  uVar3 = *(undefined4 *)(DAT_00038390 + 0x38358);
  pcVar4 = *(char **)(DAT_00038394 + 0x3835a);
  do {
    iVar1 = getItemTotalCount(uVar3,(int)*pcVar4,
                              (int)*(short *)(iVar5 * 0xe + *(int *)(DAT_00038398 + 0x38366) + 2));
    iVar2 = iVar5 + *(int *)(DAT_0003839c + 0x3837e);
    iVar5 = iVar5 + 1;
    *(bool *)iVar2 = 2 < iVar1;
  } while (iVar5 != 0x30);
  return;
}

