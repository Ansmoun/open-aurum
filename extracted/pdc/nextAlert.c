// nextAlert @ 0005b3f0

bool nextAlert(void)

{
  int iVar1;
  undefined4 in_r3;
  int *piVar2;
  bool bVar3;
  
  piVar2 = *(int **)(DAT_0005b430 + 0x5b3f8);
  iVar1 = *piVar2;
  *piVar2 = iVar1 + 1;
  if (0x10 < iVar1 + 1) {
    *piVar2 = 0;
  }
  iVar1 = *piVar2;
  bVar3 = iVar1 == **(int **)(DAT_0005b434 + 0x5b410);
  if (!bVar3) {
    setEventPopup((int)*(char *)(*(int *)(DAT_0005b438 + 0x5b41c) + iVar1),
                  *(undefined4 *)(iVar1 * 4 + *(int *)(DAT_0005b43c + 0x5b426)),iVar1 * 4,
                  *(int *)(DAT_0005b43c + 0x5b426),in_r3);
  }
  return bVar3;
}

