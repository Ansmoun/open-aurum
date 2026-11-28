// handleLootDropItem @ 0005e9b0

undefined8 handleLootDropItem(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar3 = 0;
  iVar2 = *(int *)(DAT_0005ea0c + 0x5e9bc);
  iVar4 = 0;
  uVar5 = 0;
  do {
    iVar1 = iVar3 + iVar2;
    iVar1 = withinRange(param_1,param_2,*(undefined4 *)(iVar1 + 4),*(undefined4 *)(iVar1 + 8),
                        param_1,param_2,param_3);
    if ((iVar1 < 0x385) && (iVar1 = getDropItem(iVar4 * 0x54 + iVar2,0), iVar1 != 0)) {
      uVar5 = 1;
      if (0x7f < **(byte **)(DAT_0005ea10 + 0x5e9f0)) {
        play(0x1e,0);
      }
    }
    iVar3 = iVar3 + 0x54;
    iVar4 = iVar4 + 1;
  } while (iVar3 != DAT_0005ea14);
  return CONCAT44(param_1,uVar5);
}

