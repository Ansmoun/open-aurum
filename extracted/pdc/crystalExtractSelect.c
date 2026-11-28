// crystalExtractSelect @ 0003b754

undefined8 crystalExtractSelect(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  iVar1 = getMainInvenItemIndex();
  iVar4 = iVar1 * 0x6a + *(int *)(DAT_0003b7c0 + 0x3b764);
  iVar1 = iVar4;
  for (iVar3 = 0; iVar2 = (int)*(char *)(iVar4 + 4), iVar3 < iVar2; iVar3 = iVar3 + 1) {
    if (-1 < *(short *)(iVar1 + 6)) {
      putItemToInven((int)*(short *)(iVar1 + 6),1,0,iVar2,param_1,param_2);
      *(undefined2 *)(iVar1 + 6) = 0xffff;
    }
    iVar1 = iVar1 + 2;
  }
  removeItemFromInven((int)*(short *)**(undefined4 **)(DAT_0003b7c4 + 0x3b796),1);
  uVar6 = 1;
  uVar5 = 0xffffffff;
  setPopupInfo(0,0xffffffff,DAT_0003b7c8 + 0x3b7ac,DAT_0003b7cc);
  play(0x1b,0);
  return CONCAT44(uVar6,uVar5);
}

