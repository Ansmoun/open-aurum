// addKill @ 0006af28

void addKill(void)

{
  int iVar1;
  short *psVar2;
  short sVar3;
  int iVar4;
  
  iVar4 = DAT_0006af84;
  updateCashDungeonMonsterTotalCount();
  iVar4 = iVar4 + 0x6af36;
  iVar1 = **(char **)(iVar4 + DAT_0006af88) * 4;
  *(int *)(iVar1 + *(int *)(iVar4 + DAT_0006af8c)) =
       *(int *)(iVar1 + *(int *)(iVar4 + DAT_0006af8c)) + 1;
  psVar2 = *(short **)(iVar4 + DAT_0006af94);
  if (**(int **)(iVar4 + DAT_0006af98) == **(int **)(iVar4 + DAT_0006af90)) {
    sVar3 = *psVar2 + 1;
    *psVar2 = sVar3;
    if (1 < sVar3) {
      **(undefined1 **)(iVar4 + DAT_0006af9c) = (char)sVar3;
      **(undefined1 **)(iVar4 + DAT_0006afa0) = 0xf;
    }
  }
  else {
    **(int **)(iVar4 + DAT_0006af98) = **(int **)(iVar4 + DAT_0006af90);
    *psVar2 = 1;
  }
  return;
}

