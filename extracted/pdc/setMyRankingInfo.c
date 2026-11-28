// setMyRankingInfo @ 0002dd34

void setMyRankingInfo(void)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  uint *puVar4;
  uint uVar5;
  char *pcVar6;
  int *piVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int *piVar13;
  int *piVar14;
  int *piVar15;
  int iVar16;
  int *piVar17;
  bool bVar18;
  int local_64;
  uint local_60;
  int local_5c;
  uint local_58;
  int local_54;
  uint local_50;
  int *local_4c;
  int local_38;
  
  iVar8 = DAT_0002df34;
  iVar10 = DAT_0002df2c + 0x2dd42;
  puVar4 = *(uint **)(iVar10 + DAT_0002df30);
  *puVar4 = 0;
  puVar4[1] = 0;
  iVar11 = DAT_0002df38;
  piVar3 = *(int **)(iVar10 + iVar8);
  *piVar3 = 0;
  piVar1 = *(int **)(iVar10 + iVar11);
  local_58 = puVar4[1];
  *piVar1 = 0;
  iVar8 = DAT_0002df40;
  piVar15 = *(int **)(iVar10 + DAT_0002df3c);
  *piVar15 = 0;
  iVar11 = DAT_0002df44;
  piVar13 = *(int **)(iVar10 + iVar8);
  local_50 = 0;
  *piVar13 = 0;
  piVar7 = *(int **)(iVar10 + iVar11);
  local_38 = *piVar7;
  local_4c = *(int **)(iVar10 + DAT_0002df48);
  local_64 = 0;
  do {
    iVar16 = 0x1d;
    iVar8 = *local_4c;
    local_4c = local_4c + 1;
    local_54 = 2;
    local_60 = 0;
    local_5c = 0;
    for (iVar11 = 1; iVar12 = DAT_0002df54, iVar11 < iVar8; iVar11 = iVar11 + 1) {
      uVar2 = iVar16 * iVar11;
      if (0x14 < iVar11) {
        if (iVar11 < 0x1e) {
          uVar2 = local_54 * iVar11 * (iVar11 >> 1);
        }
        else {
          iVar12 = __divsi3(iVar11,3);
          uVar2 = local_54 * iVar11 * iVar12 + 4000;
        }
      }
      bVar18 = CARRY4(local_60,uVar2);
      local_60 = local_60 + uVar2;
      local_5c = local_5c + ((int)uVar2 >> 0x1f) + (uint)bVar18;
      local_54 = local_54 + 1;
      iVar16 = iVar16 + 9;
    }
    uVar5 = *(uint *)(*(int *)(iVar10 + DAT_0002df4c) + local_64 * 4);
    uVar2 = local_60 + 1 + uVar5;
    uVar5 = local_5c + (uint)(0xfffffffe < local_60) + ((int)uVar5 >> 0x1f) +
            (uint)CARRY4(local_60 + 1,uVar5);
    if (((int)local_58 < (int)uVar5) || ((uVar5 == local_58 && (local_50 < uVar2)))) {
      local_38 = (int)*(char *)(*(int *)(iVar10 + DAT_0002df50) + local_64);
      local_58 = uVar5;
      local_50 = uVar2;
    }
    local_64 = local_64 + 1;
  } while (local_64 != 3);
  *puVar4 = local_50;
  local_64 = *piVar15;
  puVar4[1] = local_58;
  *piVar7 = local_38;
  piVar7 = *(int **)(iVar10 + iVar12);
  local_54 = *piVar7;
  iVar8 = *piVar3;
  piVar17 = *(int **)(iVar10 + DAT_0002df58);
  local_60 = *piVar17;
  iVar11 = *piVar1;
  piVar14 = *(int **)(iVar10 + DAT_0002df5c);
  local_58 = *piVar13;
  local_50 = *piVar14;
  piVar9 = *(int **)(iVar10 + DAT_0002df60);
  local_4c = (int *)*piVar9;
  pcVar6 = *(char **)(iVar10 + DAT_0002df50);
  iVar16 = 0;
  do {
    iVar12 = *(int *)(*(int *)(iVar10 + DAT_0002df64) + iVar16);
    if (iVar8 < iVar12) {
      local_54 = (int)*pcVar6;
      iVar8 = iVar12;
    }
    iVar12 = *(int *)(*(int *)(iVar10 + DAT_0002df68) + iVar16);
    if (iVar11 < iVar12) {
      local_60 = (uint)*pcVar6;
      iVar11 = iVar12;
    }
    iVar12 = *(int *)(*(int *)(iVar10 + DAT_0002df6c) + iVar16);
    if (local_64 < iVar12) {
      local_50 = (uint)*pcVar6;
      local_64 = iVar12;
    }
    iVar12 = *(int *)(*(int *)(iVar10 + DAT_0002df70) + iVar16);
    if ((int)local_58 < iVar12) {
      local_4c = (int *)(int)*pcVar6;
      local_58 = iVar12;
    }
    iVar16 = iVar16 + 4;
    pcVar6 = pcVar6 + 1;
  } while (iVar16 != 0xc);
  *piVar3 = iVar8;
  *piVar7 = local_54;
  *piVar1 = iVar11;
  *piVar17 = local_60;
  *piVar15 = local_64;
  *piVar14 = local_50;
  *piVar13 = local_58;
  *piVar9 = (int)local_4c;
  return;
}

