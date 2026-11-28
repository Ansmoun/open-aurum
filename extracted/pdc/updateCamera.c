// updateCamera @ 00034098

bool updateCamera(int param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  short sVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  undefined2 uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  short sVar18;
  int iVar19;
  bool bVar20;
  short local_34;
  
  iVar17 = DAT_0003433c;
  *(undefined1 *)(param_1 + DAT_00034338) = 0;
  iVar12 = DAT_0003434c;
  iVar4 = DAT_00034344;
  cVar1 = *(char *)(param_1 + iVar17);
  iVar17 = DAT_00034340 + 0x340b0;
  if (cVar1 == '\0') {
    *(undefined2 *)(param_1 + DAT_00034344) = *(undefined2 *)(param_1 + DAT_00034348);
    uVar13 = *(undefined2 *)(param_1 + DAT_0003434c);
  }
  else {
    if (cVar1 == '\x01') {
      iVar14 = (int)*(short *)(param_1 + DAT_00034348);
      if (iVar14 != -1) {
        sVar7 = *(short *)(param_1 + DAT_00034344);
        iVar8 = (int)sVar7;
        if (iVar8 < iVar14) {
          sVar7 = sVar7 + 0x12;
          if (0x11 < iVar14 - iVar8) goto LAB_000341a4;
LAB_000341a8:
          *(short *)(param_1 + DAT_00034344) = *(short *)(param_1 + DAT_00034348);
        }
        else {
          if (iVar8 - iVar14 < 0x12) goto LAB_000341a8;
          sVar7 = sVar7 + -0x12;
LAB_000341a4:
          *(short *)(param_1 + DAT_00034344) = sVar7;
        }
        sVar7 = *(short *)(param_1 + DAT_00034354);
        iVar8 = (int)*(short *)(param_1 + iVar12);
        iVar14 = (int)sVar7;
        if (iVar14 < iVar8) {
          sVar7 = sVar7 + 0x12;
          if (0x11 < iVar8 - iVar14) {
LAB_000341ce:
            *(short *)(param_1 + DAT_00034354) = sVar7;
            goto LAB_000341f2;
          }
        }
        else if (0x11 < iVar14 - iVar8) {
          sVar7 = sVar7 + -0x12;
          goto LAB_000341ce;
        }
        *(short *)(param_1 + DAT_00034354) = *(short *)(param_1 + iVar12);
        goto LAB_000341f2;
      }
      sVar18 = *(short *)(param_1 + DAT_00034344);
      iVar14 = *(int *)(iVar17 + DAT_00034350);
      iVar15 = (int)*(short *)(param_1 + DAT_0003434c);
      sVar7 = *(short *)(iVar15 * 0x1e0 + iVar14 + 0x92);
      iVar12 = (int)sVar18;
      iVar8 = (int)sVar7;
      if (iVar12 < iVar8) {
        if (iVar8 - iVar12 < 0x12) goto LAB_0003411e;
        sVar18 = sVar18 + 0x12;
LAB_0003411a:
        *(short *)(param_1 + DAT_00034344) = sVar18;
      }
      else {
        if (0x11 < iVar12 - iVar8) {
          sVar18 = sVar18 + -0x12;
          goto LAB_0003411a;
        }
LAB_0003411e:
        *(short *)(param_1 + DAT_00034344) = sVar7;
      }
      sVar18 = *(short *)(param_1 + DAT_00034354);
      sVar7 = *(short *)(iVar14 + iVar15 * 0x1e0 + 0x94);
      iVar12 = (int)sVar18;
      iVar8 = (int)sVar7;
      if (iVar12 < iVar8) {
        if (iVar8 - iVar12 < 0x12) goto LAB_0003415c;
        sVar18 = sVar18 + 0x12;
LAB_00034158:
        *(short *)(param_1 + DAT_00034354) = sVar18;
      }
      else {
        if (0x11 < iVar12 - iVar8) {
          sVar18 = sVar18 + -0x12;
          goto LAB_00034158;
        }
LAB_0003415c:
        *(short *)(param_1 + DAT_00034354) = sVar7;
      }
      iVar14 = iVar14 + iVar15 * 0x1e0;
      if ((*(short *)(param_1 + iVar4) == *(short *)(iVar14 + 0x92)) &&
         (*(short *)(param_1 + DAT_00034354) == *(short *)(iVar14 + 0x94))) {
        *(undefined1 *)(param_1 + DAT_0003433c) = 2;
      }
      goto LAB_000341f2;
    }
    if (cVar1 != '\x02') goto LAB_000341f2;
    iVar12 = *(int *)(iVar17 + DAT_00034350) + *(short *)(param_1 + DAT_0003434c) * 0x1e0;
    *(undefined2 *)(param_1 + DAT_00034344) = *(undefined2 *)(iVar12 + 0x92);
    uVar13 = *(undefined2 *)(iVar12 + 0x94);
  }
  *(undefined2 *)(param_1 + DAT_00034354) = uVar13;
LAB_000341f2:
  iVar8 = DAT_00034360;
  iVar14 = DAT_0003435c;
  iVar12 = DAT_00034354;
  iVar16 = **(int **)(iVar17 + DAT_00034358);
  sVar3 = *(short *)(param_1 + iVar4) - (short)iVar16;
  *(short *)(param_1 + DAT_0003435c) = sVar3;
  iVar15 = DAT_00034364;
  iVar8 = **(int **)(iVar17 + iVar8);
  local_34 = *(short *)(param_1 + iVar12) - (short)iVar8;
  *(short *)(param_1 + DAT_00034364) = local_34;
  iVar12 = DAT_00034370;
  piVar9 = *(int **)(iVar17 + DAT_00034368);
  iVar10 = *piVar9;
  sVar7 = sVar3 + (short)iVar10;
  *(short *)(param_1 + DAT_0003436c) = sVar7;
  piVar11 = *(int **)(iVar17 + iVar12);
  iVar12 = *piVar11;
  sVar18 = local_34 + (short)iVar12;
  *(short *)(param_1 + DAT_00034374) = sVar18;
  if (sVar3 < 0) {
    *(undefined2 *)(param_1 + iVar14) = 0;
  }
  if (local_34 < 0) {
    *(undefined2 *)(param_1 + iVar15) = 0;
  }
  iVar19 = (int)*(short *)(param_1 + DAT_00034378);
  if (iVar19 <= sVar7) {
    *(short *)(param_1 + iVar14) = *(short *)(param_1 + DAT_00034378) - (short)iVar10;
  }
  iVar5 = (int)*(short *)(param_1 + DAT_0003437c);
  if (iVar5 <= sVar18) {
    *(short *)(param_1 + iVar15) = *(short *)(param_1 + DAT_0003437c) - (short)iVar12;
  }
  if (iVar19 < iVar10) {
    *(short *)(param_1 + iVar14) = (short)(iVar19 - iVar10 >> 1);
  }
  if (iVar5 < iVar12) {
    *(short *)(param_1 + iVar15) = (short)(iVar5 - iVar12 >> 1);
  }
  if (**(char **)(iVar17 + DAT_00034380) != '\0') {
    sVar3 = *(short *)(param_1 + iVar14);
    pcVar6 = *(char **)(iVar17 + DAT_00034384);
    if (((((sVar3 < iVar16) || (sVar7 - iVar16 < (int)sVar3)) ||
         (*(short *)(param_1 + iVar15) < iVar8)) ||
        (sVar18 - iVar8 < (int)*(short *)(param_1 + iVar15))) && ('\x02' < *pcVar6)) {
      *pcVar6 = '\x02';
    }
    if (**(int **)(iVar17 + DAT_00034388) << 0x1f < 0) {
      cVar1 = *pcVar6;
      *(short *)(param_1 + iVar14) = sVar3 - cVar1;
      sVar7 = *(short *)(param_1 + iVar15) - (short)cVar1;
    }
    else {
      cVar1 = *pcVar6;
      *(short *)(param_1 + iVar14) = cVar1 + sVar3;
      sVar7 = (short)cVar1 + *(short *)(param_1 + iVar15);
    }
    *(short *)(param_1 + iVar15) = sVar7;
  }
  sVar7 = *(short *)(param_1 + iVar14);
  sVar3 = (short)*piVar9 + sVar7;
  *(short *)(param_1 + DAT_00034454) = sVar3;
  iVar12 = DAT_0003445c;
  sVar18 = *(short *)(param_1 + iVar15);
  sVar2 = (short)*piVar11 + sVar18;
  *(short *)(param_1 + DAT_00034458) = sVar2;
  if (((*(short *)(param_1 + iVar12) <= sVar3) || (*(short *)(param_1 + DAT_00034460) <= sVar2)) ||
     ((sVar7 < 0 || (sVar18 < 0)))) {
    *(undefined1 *)(param_1 + DAT_00034464) = 1;
  }
  iVar12 = DAT_00034468;
  setDrawLimit(param_1);
  bVar20 = true;
  if (*(char *)(param_1 + iVar12) == '\x01') {
    if (*(short *)(param_1 + DAT_0003446c) == -1) {
      iVar17 = *(int *)(iVar17 + DAT_00034474) + *(short *)(param_1 + DAT_00034470) * 0x1e0;
      bVar20 = false;
      if (*(short *)(param_1 + iVar4) == *(short *)(iVar17 + 0x92)) {
        bVar20 = *(short *)(param_1 + DAT_00034478) == *(short *)(iVar17 + 0x94);
      }
    }
    else {
      bVar20 = false;
      if ((*(short *)(param_1 + iVar4) == *(short *)(param_1 + DAT_0003446c)) &&
         (*(short *)(param_1 + DAT_00034478) == *(short *)(param_1 + DAT_00034470))) {
        *(undefined1 *)(param_1 + DAT_00034468) = 0;
        bVar20 = true;
      }
    }
  }
  return bVar20;
}

