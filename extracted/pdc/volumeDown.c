// volumeDown @ 000689c8

void volumeDown(void)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = *(int **)(DAT_000689ec + 0x689d0);
  iVar1 = *piVar2;
  *piVar2 = iVar1 + -1;
  if (iVar1 + -1 < 0) {
    *piVar2 = **(int **)(DAT_000689f0 + 0x689e0);
  }
  soundSetting();
  return;
}

