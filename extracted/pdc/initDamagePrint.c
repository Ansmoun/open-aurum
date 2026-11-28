// initDamagePrint @ 00056b80

void initDamagePrint(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = *(int *)(DAT_00056b9c + 0x56b8c);
  do {
    *(undefined1 *)(iVar2 + iVar1) = 0xff;
    iVar1 = iVar1 + 0xc;
  } while (iVar1 != 0xf0);
  initCriticalPrint();
  return;
}

