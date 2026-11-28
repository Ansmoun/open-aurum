// getUnitFromPool @ 00056dc0

int getUnitFromPool(void)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = 0;
  pcVar1 = (char *)(*(int *)(DAT_00056df4 + 0x56dc8) + 0xd8);
  do {
    if (*pcVar1 == '\0') {
      iVar2 = *(int *)(DAT_00056df4 + 0x56dc8) + iVar2 * 0x1e0;
      *(undefined1 *)(iVar2 + 0xd8) = 1;
      return iVar2;
    }
    iVar2 = iVar2 + 1;
    pcVar1 = pcVar1 + 0x1e0;
  } while (iVar2 != 0x28);
  return 0;
}

