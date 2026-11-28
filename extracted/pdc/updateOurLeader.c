// updateOurLeader @ 00064f78

void updateOurLeader(void)

{
  short sVar1;
  undefined4 uVar2;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int iVar3;
  int iVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int *piVar9;
  undefined4 uVar10;
  short *psVar11;
  undefined4 *puVar12;
  
  iVar7 = DAT_000651d0 + 0x64f84;
  piVar8 = *(int **)(iVar7 + DAT_000651d4);
  iVar6 = *piVar8;
  iVar3 = **(int **)(iVar7 + DAT_000651d8);
  if (-1 < iVar3) {
    **(int **)(iVar7 + DAT_000651d8) = iVar3 + -1;
  }
  updateEventPlayTime();
  iVar3 = **(int **)(iVar7 + DAT_000651dc);
  if (0 < iVar3) {
    **(int **)(iVar7 + DAT_000651dc) = iVar3 + -1;
  }
  iVar3 = 0;
  piVar9 = *(int **)(iVar7 + DAT_000651e0);
  do {
    if ((0 < *piVar9) && (iVar4 = *piVar9 + -1, *piVar9 = iVar4, iVar4 == 0)) {
      putEvent(*(undefined4 *)(iVar7 + DAT_000651e4),2,0x10,0x12,iVar3);
    }
    iVar3 = iVar3 + 1;
    piVar9 = piVar9 + 1;
  } while (iVar3 != 5);
  iVar3 = **(int **)(iVar7 + DAT_000651e8);
  if (0 < iVar3) {
    **(int **)(iVar7 + DAT_000651e8) = iVar3 + -1;
  }
  updateSkillBuff(iVar6);
  updateUnitActionCount(iVar6);
  unitWarMove(iVar6,*(undefined4 *)(iVar7 + DAT_000651e4));
  uVar2 = 0x14;
  if (1 < *(byte *)(iVar6 + 0x96)) {
    uVar2 = 0x28;
  }
  puVar12 = *(undefined4 **)(iVar7 + DAT_000651ec);
  uVar10 = *puVar12;
  __aeabi_idivmod(uVar10,uVar2);
  if (extraout_r1 == 0) {
    iVar3 = (int)*(char *)(iVar6 + 0x2c) + *(int *)(iVar6 + 0x1c);
    *(int *)(iVar6 + 0x1c) = iVar3;
    iVar4 = (int)*(char *)(iVar6 + 0x2d) + *(int *)(iVar6 + 0x24);
    *(int *)(iVar6 + 0x24) = iVar4;
    if (*(int *)(iVar6 + 0x20) < iVar3) {
      *(int *)(iVar6 + 0x1c) = *(int *)(iVar6 + 0x20);
    }
    if (*(int *)(iVar6 + 0x28) < iVar4) {
      *(int *)(iVar6 + 0x24) = *(int *)(iVar6 + 0x28);
    }
  }
  __aeabi_idivmod(uVar10,5);
  if ((extraout_r1_00 == 0) && (0 < *(char *)(iVar6 + 0x2e))) {
    *(int *)(iVar6 + 0x1c) = *(int *)(iVar6 + 0x1c) - (int)*(char *)(iVar6 + 0x2e);
    setDamagePrint(1,(int)*(short *)(iVar6 + 0x92),(int)*(short *)(iVar6 + 0x94));
    if (*(int *)(iVar6 + 0x1c) < 1) {
      *(undefined4 *)(iVar6 + 0x1c) = 0;
      if (*(char *)(iVar6 + 0x96) != '\x04') {
        setUnitStatus(iVar6,4);
      }
    }
  }
  iVar3 = *(int *)(iVar7 + DAT_000651f0);
  psVar11 = (short *)(iVar3 + 2);
  do {
    if (-1 < *psVar11) {
      sVar1 = psVar11[2];
      if (0 < sVar1) {
        if (sVar1 <= psVar11[3]) {
          psVar11[2] = sVar1 + -1;
          if ((0 < (short)(sVar1 + -1)) && (iVar4 = getBladeSkill(3), 0 < iVar4)) {
            uVar2 = getBladeSkill(3);
            sVar1 = __divsi3(uVar2,5);
            sVar1 = (short)((10 - sVar1) / 2) + 1;
            if (sVar1 < 1) {
              sVar1 = 1;
            }
            __aeabi_idivmod(*puVar12,(int)sVar1);
            if (extraout_r1_01 == 0) {
              psVar11[2] = psVar11[2] + -1;
            }
          }
        }
      }
    }
    psVar11 = psVar11 + 5;
  } while (psVar11 != (short *)(iVar3 + 0x52));
  sVar1 = **(short **)(iVar7 + DAT_000651f4);
  if ((0 < sVar1) && (sVar1 <= **(short **)(iVar7 + DAT_000651f8))) {
    **(short **)(iVar7 + DAT_000651f4) = sVar1 + -1;
  }
  iVar3 = getInvenCooltimeCounter();
  if (0 < iVar3) {
    setInvenCooltimeCounter(iVar3 + -1);
  }
  if (*(char *)(iVar6 + 0x96) == '\x05') {
    if (*(short *)(iVar6 + 0xac) < 5) goto LAB_00065180;
    *(undefined1 *)(iVar6 + 0xc9) = *(undefined1 *)(iVar6 + 0xca);
    *(undefined4 *)(iVar6 + 0xcc) = *(undefined4 *)(iVar6 + 0xd0);
  }
  else {
    if (*(char *)(iVar6 + 0x96) != '\v') goto LAB_00065180;
    if (*(byte *)(iVar6 + 0x98) < 0x3f) {
      if ((*(byte *)((char)*(byte *)(iVar6 + 0x98) * 0x23 + (int)*(short *)(iVar6 + 0xac) +
                    *(int *)(iVar7 + DAT_000651fc)) < 0x80) && (*(short *)(iVar6 + 0xac) < 0x22))
      goto LAB_00065180;
    }
  }
  setUnitStatus(iVar6,0);
LAB_00065180:
  cVar5 = '\0';
  piVar8 = piVar8 + 0x50;
  iVar3 = *(int *)(iVar7 + DAT_00065200);
  while( true ) {
    if (*(char *)(iVar3 + 2) <= cVar5) break;
    iVar6 = *piVar8;
    piVar8 = piVar8 + 1;
    updateUnitActionCount(iVar6);
    cVar5 = cVar5 + '\x01';
  }
  return;
}

