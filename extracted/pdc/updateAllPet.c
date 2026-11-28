// updateAllPet @ 0006ba94

void updateAllPet(void)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  ushort *puVar4;
  int *piVar5;
  int *piVar6;
  
  uVar2 = DAT_0006bac8;
  piVar5 = *(int **)(DAT_0006bac4 + 0x6baa0);
  piVar6 = piVar5 + 6;
  do {
    iVar3 = *piVar5;
    piVar5 = piVar5 + 1;
    if (iVar3 != 0) {
      puVar4 = (ushort *)(iVar3 + 0xac);
      uVar1 = *puVar4;
      *puVar4 = uVar1 + 1;
      if (uVar2 < (ushort)(uVar1 + 1)) {
        *puVar4 = 0;
      }
    }
  } while (piVar5 != piVar6);
  return;
}

