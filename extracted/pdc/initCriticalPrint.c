// initCriticalPrint @ 00056b68

void initCriticalPrint(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = *(int *)(DAT_00056b7c + 0x56b72);
  do {
    *(undefined1 *)(iVar2 + iVar1) = 0xff;
    iVar1 = iVar1 + 0xc;
  } while (iVar1 != 0x78);
  return;
}

