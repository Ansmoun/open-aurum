// resetCombo @ 0005b980

void resetCombo(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = DAT_0005b9bc + 0x5b98a;
  cVar1 = **(char **)(iVar2 + DAT_0005b9c0);
  if (-1 < cVar1) {
    **(undefined1 **)(iVar2 + DAT_0005b9c4) = 0;
    **(undefined1 **)(iVar2 + DAT_0005b9c8) = 0xff;
    **(undefined2 **)(iVar2 + DAT_0005b9cc) = 0xffff;
    *(undefined1 *)(*(int *)(iVar2 + DAT_0005b9d0) + (int)cVar1) = 0xff;
    **(undefined1 **)(iVar2 + DAT_0005b9d4) = 0;
  }
  return;
}

