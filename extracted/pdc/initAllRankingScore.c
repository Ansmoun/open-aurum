// initAllRankingScore @ 0002dbcc

void initAllRankingScore(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  
  iVar2 = DAT_0002dc10 + 0x2dbd8;
  iVar4 = *(int *)(iVar2 + DAT_0002dc14);
  iVar3 = 0;
  iVar5 = *(int *)(iVar2 + DAT_0002dc18);
  iVar1 = *(int *)(iVar2 + DAT_0002dc1c);
  do {
    *(undefined4 *)(iVar3 + iVar5) = 0;
    *(undefined4 *)(iVar3 + iVar4) = 0;
    *(undefined4 *)(iVar3 + iVar1) = 0;
    *(undefined4 *)(iVar3 + *(int *)(iVar2 + DAT_0002dc20)) = 0;
    *(undefined4 *)(iVar3 + *(int *)(iVar2 + DAT_0002dc24)) = 0;
    puVar6 = (undefined4 *)(iVar3 + *(int *)(iVar2 + DAT_0002dc28));
    iVar3 = iVar3 + 4;
    *puVar6 = 0;
  } while (iVar3 != 0xc);
  return;
}

