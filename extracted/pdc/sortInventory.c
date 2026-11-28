// sortInventory @ 000729d8

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000729e6) */
/* WARNING: Removing unreachable block (ram,0x000729e6) */

void sortInventory(undefined4 param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short *psVar4;
  short *psVar5;
  short sVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  
  iVar9 = DAT_00072cfc + 0x729e2;
  switch(param_1) {
  case 0:
    psVar4 = *(short **)(iVar9 + DAT_00072d24);
    uVar7 = (uint)**(char **)(iVar9 + DAT_00072d20);
    psVar5 = psVar4;
    for (sVar3 = 0; (int)sVar3 < (int)uVar7; sVar3 = sVar3 + 1) {
      *psVar5 = sVar3;
      psVar5 = psVar5 + 1;
    }
    while( true ) {
      uVar8 = uVar7 - 1;
      uVar7 = uVar8 & 0xffff;
      sVar3 = (short)uVar8;
      if (sVar3 < 1) break;
      iVar10 = 0;
      for (sVar6 = 1; sVar6 != sVar3; sVar6 = sVar6 + 1) {
        sVar1 = *(short *)((int)psVar4 + iVar10 + 2);
        sVar2 = *(short *)((int)psVar4 + iVar10 + 4);
        if (*(short *)(sVar2 * 0x6a + *(int *)(iVar9 + DAT_00072d28)) <
            *(short *)(sVar1 * 0x6a + *(int *)(iVar9 + DAT_00072d28))) {
          *(short *)((int)psVar4 + iVar10 + 2) = sVar2;
          *(short *)((int)psVar4 + iVar10 + 4) = sVar1;
        }
        iVar10 = iVar10 + 2;
      }
    }
    break;
  case 1:
    psVar4 = *(short **)(iVar9 + DAT_00072d1c);
    uVar7 = (uint)**(char **)(iVar9 + DAT_00072d18);
    psVar5 = psVar4;
    for (sVar3 = 0; (int)sVar3 < (int)uVar7; sVar3 = sVar3 + 1) {
      *psVar5 = sVar3;
      psVar5 = psVar5 + 1;
    }
    while( true ) {
      uVar8 = uVar7 - 1;
      uVar7 = uVar8 & 0xffff;
      sVar3 = (short)uVar8;
      if (sVar3 < 2) break;
      iVar10 = 0;
      for (sVar6 = 2; sVar6 != sVar3; sVar6 = sVar6 + 1) {
        sVar1 = *(short *)((int)psVar4 + iVar10 + 6);
        sVar2 = *(short *)((int)psVar4 + iVar10 + 4);
        if (*(short *)(sVar1 * 0x6a + *(int *)(iVar9 + DAT_00072d2c)) <
            *(short *)(sVar2 * 0x6a + *(int *)(iVar9 + DAT_00072d2c))) {
          *(short *)((int)psVar4 + iVar10 + 4) = sVar1;
          *(short *)((int)psVar4 + iVar10 + 6) = sVar2;
        }
        iVar10 = iVar10 + 2;
      }
    }
    break;
  case 2:
    psVar4 = *(short **)(iVar9 + DAT_00072d14);
    uVar7 = (uint)**(char **)(iVar9 + DAT_00072d10);
    psVar5 = psVar4;
    for (sVar3 = 0; (int)sVar3 < (int)uVar7; sVar3 = sVar3 + 1) {
      *psVar5 = sVar3;
      psVar5 = psVar5 + 1;
    }
    while( true ) {
      uVar8 = uVar7 - 1;
      uVar7 = uVar8 & 0xffff;
      sVar3 = (short)uVar8;
      if (sVar3 < 2) break;
      iVar10 = 0;
      for (sVar6 = 2; sVar6 != sVar3; sVar6 = sVar6 + 1) {
        sVar1 = *(short *)((int)psVar4 + iVar10 + 4);
        sVar2 = *(short *)((int)psVar4 + iVar10 + 6);
        if (*(short *)(sVar2 * 0x6a + *(int *)(iVar9 + DAT_00072d30)) <
            *(short *)(sVar1 * 0x6a + *(int *)(iVar9 + DAT_00072d30))) {
          *(short *)((int)psVar4 + iVar10 + 4) = sVar2;
          *(short *)((int)psVar4 + iVar10 + 6) = sVar1;
        }
        iVar10 = iVar10 + 2;
      }
    }
    break;
  case 3:
    psVar4 = *(short **)(iVar9 + DAT_00072d0c);
    uVar7 = (uint)**(char **)(iVar9 + DAT_00072d08);
    psVar5 = psVar4;
    for (sVar3 = 0; (int)sVar3 < (int)uVar7; sVar3 = sVar3 + 1) {
      *psVar5 = sVar3;
      psVar5 = psVar5 + 1;
    }
    while( true ) {
      uVar8 = uVar7 - 1;
      uVar7 = uVar8 & 0xffff;
      sVar3 = (short)uVar8;
      if (sVar3 < 2) break;
      iVar10 = 0;
      for (sVar6 = 2; sVar6 != sVar3; sVar6 = sVar6 + 1) {
        sVar1 = *(short *)((int)psVar4 + iVar10 + 6);
        sVar2 = *(short *)((int)psVar4 + iVar10 + 4);
        if (*(short *)(sVar1 * 0x6a + *(int *)(iVar9 + DAT_00072d34)) <
            *(short *)(sVar2 * 0x6a + *(int *)(iVar9 + DAT_00072d34))) {
          *(short *)((int)psVar4 + iVar10 + 4) = sVar1;
          *(short *)((int)psVar4 + iVar10 + 6) = sVar2;
        }
        iVar10 = iVar10 + 2;
      }
    }
    break;
  case 5:
    psVar4 = *(short **)(iVar9 + DAT_00072d04);
    uVar7 = (uint)**(char **)(iVar9 + DAT_00072d00);
    psVar5 = psVar4;
    for (sVar3 = 0; (int)sVar3 < (int)uVar7; sVar3 = sVar3 + 1) {
      *psVar5 = sVar3;
      psVar5 = psVar5 + 1;
    }
    while( true ) {
      uVar8 = uVar7 - 1;
      uVar7 = uVar8 & 0xffff;
      sVar3 = (short)uVar8;
      if (sVar3 < 2) break;
      iVar10 = 0;
      for (sVar6 = 2; sVar6 != sVar3; sVar6 = sVar6 + 1) {
        sVar1 = *(short *)((int)psVar4 + iVar10 + 4);
        sVar2 = *(short *)((int)psVar4 + iVar10 + 6);
        if (*(short *)(sVar2 * 0x6a + *(int *)(iVar9 + DAT_00072d38)) <
            *(short *)(sVar1 * 0x6a + *(int *)(iVar9 + DAT_00072d38))) {
          *(short *)((int)psVar4 + iVar10 + 4) = sVar2;
          *(short *)((int)psVar4 + iVar10 + 6) = sVar1;
        }
        iVar10 = iVar10 + 2;
      }
    }
  }
  return;
}

