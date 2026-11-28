// drawMonsterBuffIcon @ 00067f20

void drawMonsterBuffIcon(int param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int local_70 [23];
  
  sVar2 = *(short *)(param_1 + 0x92);
  puVar7 = (undefined4 *)(DAT_00068008 + 0x67f3c);
  sVar3 = *(short *)(*(int *)(DAT_00068000 + 0x67f38) + DAT_00068004);
  sVar4 = *(short *)(param_1 + 0x94);
  sVar5 = *(short *)(*(int *)(DAT_00068000 + 0x67f38) + DAT_0006800c);
  piVar9 = (int *)(DAT_00068010 + 0x67f54);
  memset(local_70,0,0x58);
  piVar8 = (int *)*puVar7;
  iVar10 = *piVar9;
  iVar12 = 0;
  iVar11 = 0;
  do {
    iVar6 = *piVar8;
    piVar8 = piVar8 + 1;
    cVar1 = *(char *)(iVar10 + iVar6 * 0x1a + 4);
    if ('\0' < cVar1) {
      if (cVar1 < '\x03') {
        iVar6 = checkActivatedSkillBuff(param_1);
        if (iVar6 != 0) goto LAB_00067fa8;
      }
      else if ((cVar1 == '\x03') &&
              (iVar6 = getUnitAffectedBuffIndex(iVar6),
              *(char *)(param_1 + iVar6 * 0xc + 0x1a8) != '\0')) {
LAB_00067fa8:
        local_70[iVar11] = iVar12;
        iVar11 = iVar11 + 1;
      }
    }
    iVar12 = iVar12 + 1;
    if (iVar12 == 0x16) {
      iVar10 = ((int)sVar2 - (int)sVar3) + iVar11 * -9 + 1;
      for (iVar12 = 0; iVar12 < iVar11; iVar12 = iVar12 + 1) {
        GRP_DrawSubImage(iVar10,((int)sVar4 - (int)sVar5) + -0x3c,0x12,0x12,
                         *(undefined4 *)(*(int *)(DAT_00068014 + 0x67fd4) + 8),
                         local_70[iVar12] * 0x12,0,0,0);
        iVar10 = iVar10 + 0x14;
      }
      return;
    }
  } while( true );
}

