// setItemLevel @ 00073bb0

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00073d70) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00073fd0) */
/* WARNING (jumptable): Removing unreachable block (ram,0x000740dc) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00073ea8) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00073d22) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00073e26) */
/* WARNING: Removing unreachable block (ram,0x00073d70) */
/* WARNING: Removing unreachable block (ram,0x00073fd0) */
/* WARNING: Removing unreachable block (ram,0x000740dc) */
/* WARNING: Removing unreachable block (ram,0x00073ea8) */
/* WARNING: Removing unreachable block (ram,0x00073d22) */
/* WARNING: Removing unreachable block (ram,0x00073e26) */

void setItemLevel(short *param_1,int param_2,undefined1 param_3,short param_4)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  char cVar15;
  int iVar16;
  int iVar17;
  
  iVar9 = DAT_00073eb0 + 0x73bbe;
  param_1[8] = param_4;
  *param_1 = (short)param_2;
  param_1[1] = 1;
  strcpy((char *)(param_1 + 0x15),(char *)(param_2 * 0x2d + *(int *)(iVar9 + DAT_00073eb4)));
  iVar12 = (int)*param_1;
  iVar17 = *(int *)(iVar9 + DAT_00073eb8);
  iVar16 = *(int *)(iVar9 + DAT_00073ebc);
  if ((DAT_00073ec0 < iVar12) || (*(short *)(iVar17 + iVar12 * 0x1a + 0x18) < 1)) {
    uVar2 = 0;
LAB_00073c5a:
    *(undefined1 *)(param_1 + 2) = uVar2;
  }
  else {
    if (1 < *(byte *)(iVar16 + iVar12 * 9 + 1) - 3) {
      iVar12 = getRandom(100);
      uVar2 = 0;
      if (param_1[8] < 0x1e) {
        if (0x32 < iVar12) {
          if (iVar12 - 0x33U < 0x1e) goto LAB_00073c46;
          if (0x11 < iVar12 - 0x51U) goto LAB_00073c54;
LAB_00073c50:
          uVar2 = 2;
        }
      }
      else if (0x28 < iVar12) {
        if (iVar12 - 0x29U < 0x23) {
LAB_00073c46:
          *(undefined1 *)(param_1 + 2) = 1;
          goto LAB_00073c5c;
        }
        if (iVar12 - 0x4cU < 0x14) goto LAB_00073c50;
LAB_00073c54:
        uVar2 = 3;
      }
      goto LAB_00073c5a;
    }
    uVar2 = getRandom(3);
    *(undefined1 *)(param_1 + 2) = uVar2;
  }
LAB_00073c5c:
  param_1[3] = -1;
  param_1[4] = -1;
  param_1[5] = -1;
  *(undefined1 *)(param_1 + 6) = 0;
  param_1[7] = 0;
  *(undefined1 *)(param_1 + 9) = param_3;
  if (('\x02' < *(char *)(iVar16 + *param_1 * 9 + 1)) ||
     (iVar12 = checkEquipItem((int)*(char *)(iVar16 + *param_1 * 9)), iVar12 == 0)) {
    *(undefined1 *)(param_1 + 9) = *(undefined1 *)(iVar16 + *param_1 * 9 + 1);
  }
  iVar17 = iVar17 + *param_1 * 0x1a;
  param_1[10] = *(short *)(iVar17 + 10);
  param_1[0xb] = *(short *)(iVar17 + 0xe);
  cVar3 = (char)*(undefined2 *)(iVar17 + 0x10);
  *(char *)(param_1 + 0xc) = cVar3;
  *(char *)((int)param_1 + 0x19) = (char)*(undefined2 *)(iVar17 + 0x14);
  *(undefined1 *)(param_1 + 0xd) = 0xff;
  *(undefined1 *)((int)param_1 + 0x1b) = 0xff;
  *(undefined1 *)(param_1 + 0xe) = 0xff;
  *(undefined1 *)((int)param_1 + 0x1d) = 0xff;
  sVar6 = *(short *)(iVar17 + 0x12);
  param_1[0xf] = sVar6;
  param_1[0x10] = *(short *)(iVar17 + 0x16);
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  if (*(byte *)(param_1 + 9) - 3 < 2) {
    sVar6 = getLegendBonusValue((int)sVar6,(int)param_1[8],(int)cVar3);
    param_1[0xf] = sVar6;
    sVar6 = getLegendBonusValue((int)param_1[0x10],(int)param_1[8],
                                (int)*(char *)((int)param_1 + 0x19));
    param_1[0x10] = sVar6;
  }
  sVar6 = param_1[8];
  iVar12 = getWeaponItemType((int)*param_1);
  sVar8 = *param_1;
  if (iVar12 == 0) {
    switch((char)param_1[9]) {
    case '\x01':
      sVar6 = sVar6 + 1;
      break;
    case '\x02':
    case '\x04':
      sVar6 = sVar6 + 3;
      break;
    case '\x03':
      sVar6 = sVar6 + 2;
    }
    iVar12 = (int)sVar6;
    sVar7 = __divsi3(iVar12 << 2,3);
    sVar6 = __divsi3(iVar12 * iVar12 * 0x23,DAT_00073ec4);
    sVar6 = sVar7 + 0x21 + sVar6;
    param_1[0xb] = sVar6;
    bVar1 = *(byte *)(iVar16 + sVar8 * 9);
    if (8 < bVar1) goto switchD_00073e26_default;
    iVar12 = (int)sVar6;
    switch(bVar1) {
    case 0:
      break;
    case 1:
      iVar12 = iVar12 * 3;
      goto LAB_00073dd0;
    case 2:
      uVar10 = 0x32;
      goto LAB_00073d9e;
    case 3:
      uVar10 = 0x14;
      goto LAB_00073dd2;
    case 4:
      iVar16 = 0x2e;
      goto LAB_00073dce;
    case 5:
      iVar12 = iVar12 * 0x30;
      uVar10 = 100;
LAB_00073d9e:
      sVar8 = __divsi3(iVar12,uVar10);
      sVar6 = sVar6 + sVar8;
      param_1[0xb] = sVar6;
      iVar12 = (int)sVar6;
      iVar16 = 0x14;
      goto LAB_00073e00;
    case 6:
      sVar8 = __divsi3(iVar12 * 0x31,100);
      sVar6 = sVar6 + sVar8;
      param_1[0xb] = sVar6;
      iVar12 = (int)sVar6;
      iVar16 = 5;
      goto LAB_00073e00;
    case 7:
      iVar16 = 0x1b;
LAB_00073dce:
      iVar12 = iVar12 * iVar16;
LAB_00073dd0:
      uVar10 = 100;
LAB_00073dd2:
      sVar8 = __divsi3(iVar12,uVar10);
      sVar6 = sVar6 + sVar8;
      param_1[0xb] = sVar6;
      iVar12 = sVar6 * 0xf;
      iVar16 = 100;
      goto LAB_00073e00;
    case 8:
      sVar8 = __divsi3(iVar12,0x19);
      sVar6 = sVar6 + sVar8;
      param_1[0xb] = sVar6;
      iVar12 = (int)sVar6;
    }
    iVar16 = 10;
LAB_00073e00:
    sVar8 = __divsi3(iVar12,-iVar16);
    param_1[10] = sVar6 + sVar8;
    goto switchD_00073e26_default;
  }
  iVar12 = getWeaponItemType((int)sVar8);
  if (iVar12 != 1) goto switchD_00073e26_default;
  switch(*(undefined1 *)(iVar16 + *param_1 * 9)) {
  case 9:
    param_1[10] = sVar6 + 6;
    sVar6 = __divsi3((int)sVar6,10);
    param_1[0xb] = sVar6 + 5;
    goto switchD_00073e26_default;
  case 10:
    sVar6 = __divsi3(sVar6 * 9,10);
    sVar6 = sVar6 + 4;
    break;
  case 0xb:
  case 0xc:
  case 0xd:
    sVar6 = __divsi3(sVar6 * 6,10);
    sVar6 = sVar6 + 3;
    break;
  case 0xe:
    sVar6 = (sVar6 + 10) * 2;
    goto LAB_00073e74;
  case 0xf:
    sVar6 = sVar6 * 10;
LAB_00073e74:
    param_1[10] = sVar6;
    goto LAB_00073e8a;
  case 0x10:
    sVar6 = __divsi3((int)sVar6,5);
    sVar6 = sVar6 + 1;
    break;
  default:
    goto switchD_00073e26_default;
  }
  param_1[10] = sVar6;
LAB_00073e8a:
  param_1[0xb] = 0;
switchD_00073e26_default:
  iVar12 = getWeaponItemType((int)*param_1);
  if (iVar12 == -1) {
    return;
  }
  cVar3 = '\0';
  switch((char)param_1[9]) {
  case '\x01':
    cVar3 = getRandom(2);
    cVar3 = cVar3 + '\x01';
    sVar8 = __divsi3((int)param_1[0xb],100);
    sVar6 = param_1[10];
    iVar12 = (int)sVar6;
    goto LAB_00073f5e;
  case '\x02':
    cVar3 = getRandom(3);
    cVar3 = cVar3 + '\x03';
    sVar6 = param_1[10];
    sVar8 = param_1[0xb];
    break;
  case '\x03':
    sVar8 = __divsi3((int)param_1[0xb],0x32);
    sVar6 = param_1[10];
    sVar7 = __divsi3((int)sVar6,0x32);
    sVar7 = getRandom((int)sVar7);
    param_1[10] = sVar7 + sVar6;
    sVar6 = param_1[0xb];
    sVar8 = getRandom((int)sVar8);
    param_1[0xb] = sVar6 + sVar8;
    cVar3 = '\0';
    goto switchD_00073ea8_default;
  case '\x04':
    cVar3 = getRandom(3);
    sVar6 = param_1[10];
    cVar3 = cVar3 + '\x01';
    sVar8 = param_1[0xb];
    break;
  default:
    goto switchD_00073ea8_default;
  }
  sVar8 = __divsi3(sVar8 * 3,100);
  iVar12 = sVar6 * 3;
LAB_00073f5e:
  sVar7 = __divsi3(iVar12,100);
  sVar7 = getRandom((int)sVar7);
  param_1[10] = sVar7 + sVar6;
  sVar6 = param_1[0xb];
  sVar8 = getRandom((int)sVar8);
  param_1[0xb] = sVar6 + sVar8;
switchD_00073ea8_default:
  iVar12 = getWeaponItemType((int)*param_1);
  if ((iVar12 == 0) && (param_1[0xb] <= param_1[10])) {
    param_1[10] = param_1[0xb] + -1;
  }
  iVar12 = 0;
  cVar15 = '\0';
  do {
    if (*(char *)((int)param_1 + iVar12 + 0x18) != -1) {
      cVar15 = cVar15 + '\x01';
    }
    iVar12 = iVar12 + 1;
  } while (iVar12 != 5);
  iVar12 = getWeaponItemType((int)*param_1);
  if (iVar12 == 0) {
    cVar4 = '\0';
    for (cVar5 = '\0'; cVar5 < cVar3; cVar5 = cVar5 + '\x01') {
      switch((char)param_1[9]) {
      case '\x01':
        uVar10 = 8;
        break;
      case '\x02':
        uVar10 = 0xe;
        break;
      case '\x03':
      case '\x04':
        uVar10 = 0x12;
        break;
      default:
        goto switchD_00073fd0_default;
      }
      cVar4 = getRandom(uVar10);
switchD_00073fd0_default:
      sVar6 = __divsi3((int)param_1[8],10);
      iVar12 = getRandom(sVar6 + 1);
      sVar6 = __divsi3((int)param_1[8],10);
      iVar16 = (sVar6 + 1) / 2;
      if ((char)iVar12 < iVar16) {
        iVar12 = iVar16;
      }
      iVar13 = *(int *)(iVar9 + DAT_00074228);
      iVar11 = cVar4 * 2;
      iVar17 = (int)cVar15;
      iVar16 = 0;
      do {
        iVar14 = iVar16;
        if (iVar17 <= (char)iVar14) {
          iVar16 = cVar4 * 2;
          *(undefined1 *)((int)param_1 + iVar17 + 0x18) = *(undefined1 *)(iVar13 + iVar16);
          sVar6 = (short)*(char *)(iVar13 + iVar16 + 1) * (short)(char)iVar12;
          param_1[iVar17 + 0xf] = sVar6;
          if (sVar6 == 0) {
            param_1[iVar17 + 0xf] = 1;
          }
          cVar15 = cVar15 + '\x01';
          goto LAB_0007409c;
        }
        iVar16 = iVar14 + 1;
      } while (*(char *)((int)param_1 + iVar14 + 0x18) != *(char *)(iVar13 + iVar11));
      param_1[iVar14 + 0xf] =
           param_1[iVar14 + 0xf] + (short)*(char *)(iVar13 + iVar11 + 1) * (short)(char)iVar12;
LAB_0007409c:
    }
  }
  else {
    iVar12 = getWeaponItemType((int)*param_1);
    if (iVar12 == 1) {
      cVar5 = '\0';
      for (cVar4 = '\0'; cVar4 < cVar3; cVar4 = cVar4 + '\x01') {
        switch((char)param_1[9]) {
        case '\x01':
          uVar10 = 7;
          break;
        case '\x02':
          uVar10 = 0xe;
          break;
        case '\x03':
        case '\x04':
          uVar10 = 0x12;
          break;
        default:
          goto switchD_000740dc_default;
        }
        cVar5 = getRandom(uVar10);
switchD_000740dc_default:
        sVar6 = __divsi3((int)param_1[8],10);
        iVar12 = getRandom(sVar6 + 1);
        sVar6 = __divsi3((int)param_1[8],10);
        iVar16 = (sVar6 + 1) / 2;
        if ((char)iVar12 < iVar16) {
          iVar12 = iVar16;
        }
        iVar11 = *(int *)(iVar9 + DAT_0007422c);
        iVar13 = cVar5 * 2;
        iVar17 = (int)cVar15;
        iVar16 = 0;
        do {
          iVar14 = iVar16;
          if (iVar17 <= (char)iVar14) {
            iVar16 = cVar5 * 2;
            *(undefined1 *)((int)param_1 + iVar17 + 0x18) = *(undefined1 *)(iVar11 + iVar16);
            sVar6 = (short)*(char *)(iVar11 + iVar16 + 1) * (short)(char)iVar12;
            param_1[iVar17 + 0xf] = sVar6;
            if (sVar6 == 0) {
              param_1[iVar17 + 0xf] = 1;
            }
            cVar15 = cVar15 + '\x01';
            goto LAB_000741a4;
          }
          iVar16 = iVar14 + 1;
        } while (*(char *)((int)param_1 + iVar14 + 0x18) != *(char *)(iVar11 + iVar13));
        param_1[iVar14 + 0xf] =
             param_1[iVar14 + 0xf] + (short)*(char *)(iVar11 + iVar13 + 1) * (short)(char)iVar12;
LAB_000741a4:
      }
    }
  }
  return;
}

