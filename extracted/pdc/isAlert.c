// isAlert @ 0005b30c

bool isAlert(void)

{
  int iVar1;
  undefined4 in_r3;
  bool bVar2;
  
  iVar1 = **(int **)(DAT_0005b340 + 0x5b316);
  bVar2 = iVar1 != **(int **)(DAT_0005b344 + 0x5b31e);
  if (bVar2) {
    setEventPopup((int)*(char *)(*(int *)(DAT_0005b348 + 0x5b32a) + iVar1),
                  *(undefined4 *)(iVar1 * 4 + *(int *)(DAT_0005b34c + 0x5b334)),iVar1 * 4,
                  *(int *)(DAT_0005b34c + 0x5b334),in_r3);
  }
  return bVar2;
}

