// clearMissile @ 0005b494

void clearMissile(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(DAT_0005b4b0 + 0x5b49e);
  iVar1 = 0;
  do {
    *(undefined2 *)(iVar2 + iVar1) = 0xff9c;
    iVar1 = iVar1 + 0x14;
  } while (iVar1 != 300);
  return;
}

