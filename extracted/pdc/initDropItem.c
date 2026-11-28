// initDropItem @ 0005eddc

void initDropItem(void)

{
  int iVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_0005ee04;
  iVar4 = *(int *)(DAT_0005ee00 + 0x5ede8);
  iVar3 = 0;
  do {
    puVar2 = (undefined2 *)(iVar3 + iVar4);
    iVar3 = iVar3 + 0x54;
    *puVar2 = 0xffff;
    *(undefined4 *)(puVar2 + 0xe) = 0xffffffff;
  } while (iVar3 != iVar1);
  setAutoLootState(0);
  return;
}

