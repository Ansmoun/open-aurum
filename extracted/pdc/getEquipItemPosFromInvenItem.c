// getEquipItemPosFromInvenItem @ 000739c4

int getEquipItemPosFromInvenItem(short *param_1)

{
  char cVar1;
  uint uVar2;
  
  cVar1 = -1;
  uVar2 = (uint)*(byte *)(*param_1 * 9 + *(int *)(DAT_000739e8 + 0x739d0));
  if (uVar2 < 0x11) {
    cVar1 = *(char *)(DAT_000739ec + 0x73a06 + uVar2);
  }
  return (int)cVar1;
}

