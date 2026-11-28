// drawScalingUnit @ 000554b8

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00055710) */
/* WARNING: Removing unreachable block (ram,0x00055710) */

void drawScalingUnit(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                    int param_7,int param_8,int param_9,int param_10,int param_11,int param_12,
                    int param_13,int param_14)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int extraout_r2;
  int extraout_r2_00;
  int iVar4;
  int extraout_r3;
  int extraout_r3_00;
  int extraout_r3_01;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int local_84;
  int local_80;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_24;
  
  iVar3 = (int)*(short *)(param_1 + 8);
  iVar4 = DAT_0005571c + 0x554ce;
  if (iVar3 < 0) {
    FUN_00055d2c();
    iVar3 = extraout_r2;
    iVar4 = extraout_r3;
  }
  iVar3 = iVar3 * 4;
  iVar2 = *(int *)(iVar3 + *(int *)(iVar4 + DAT_00055720));
  if (iVar2 == 0) {
    FUN_00055d2c();
    iVar3 = extraout_r2_00;
    iVar4 = extraout_r3_00;
  }
  if (*(char *)(*(int *)(iVar4 + DAT_00055728) +
               (int)*(short *)(iVar3 + *(int *)(iVar4 + DAT_00055724))) <= param_6) {
    FUN_00055d2c();
    iVar4 = extraout_r3_01;
  }
  iVar3 = (int)*(char *)(param_1 + 7);
  if (iVar3 < 0) {
LAB_0005552e:
    local_48 = 0;
    local_70 = 0;
  }
  else {
    local_70 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_0005572c));
    local_48 = local_70;
    if (local_70 != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_00055734) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055730))) <= param_5)
      goto LAB_0005552e;
      local_48 = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 6);
  if (iVar3 < 0) {
LAB_00055566:
    local_4c = 0;
    local_6c = 0;
  }
  else {
    local_6c = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_00055738));
    local_4c = local_6c;
    if (local_6c != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_00055740) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_0005573c))) <= param_4)
      goto LAB_00055566;
      local_4c = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 0xc);
  if (iVar3 < 0) {
LAB_0005559e:
    local_3c = 0;
    local_60 = 0;
  }
  else {
    local_60 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_00055744));
    local_3c = local_60;
    if (local_60 != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_0005574c) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055748))) <= param_9)
      goto LAB_0005559e;
      local_3c = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 0xf);
  if (iVar3 < 0) {
LAB_000555d6:
    local_30 = 0;
    local_54 = 0;
  }
  else {
    local_54 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_00055750));
    local_30 = local_54;
    if (local_54 != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_00055758) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055754))) <= param_12)
      goto LAB_000555d6;
      local_30 = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 0x10);
  if (iVar3 < 0) {
LAB_0005560e:
    local_2c = 0;
    local_50 = 0;
  }
  else {
    local_50 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_0005575c));
    local_2c = local_50;
    if (local_50 != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_00055764) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055760))) <= param_13)
      goto LAB_0005560e;
      local_2c = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 10);
  if (iVar3 < 0) {
LAB_00055646:
    local_44 = 0;
    local_68 = 0;
  }
  else {
    local_68 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_00055768));
    local_44 = local_68;
    if (local_68 != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_00055770) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_0005576c))) <= param_7)
      goto LAB_00055646;
      local_44 = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 0xd);
  if (iVar3 < 0) {
LAB_0005567e:
    local_38 = 0;
    local_5c = 0;
  }
  else {
    local_5c = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_00055774));
    local_38 = local_5c;
    if (local_5c != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_0005577c) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055778))) <= param_10)
      goto LAB_0005567e;
      local_38 = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 0xb);
  if (iVar3 < 0) {
LAB_000556b6:
    local_40 = 0;
    local_64 = 0;
  }
  else {
    local_64 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_00055780));
    local_40 = local_64;
    if (local_64 != 0) {
      if (*(char *)(*(int *)(iVar4 + DAT_00055788) +
                   (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055784))) <= param_8)
      goto LAB_000556b6;
      local_40 = 1;
    }
  }
  iVar3 = (int)*(char *)(param_1 + 0xe);
  if (-1 < iVar3) {
    local_58 = *(int *)(iVar3 * 4 + *(int *)(iVar4 + DAT_0005578c));
    local_34 = local_58;
    if (local_58 == 0) goto LAB_000556f4;
    if (param_11 <
        *(char *)(*(int *)(iVar4 + DAT_00055794) +
                 (int)*(char *)(iVar3 * 2 + *(int *)(iVar4 + DAT_00055790)))) {
      local_34 = 1;
      goto LAB_000556f4;
    }
  }
  local_34 = 0;
  local_58 = 0;
LAB_000556f4:
  local_24 = 0;
  iVar3 = *(int *)(iVar4 + DAT_00055798);
  do {
    switch(*(undefined1 *)(param_14 * 4 + iVar3 + local_24)) {
    case 0:
      if (local_48 != 0) {
        iVar6 = local_70 + param_5 * 5;
        iVar9 = iVar2 + param_6 * 0x13;
        iVar5 = (int)*(char *)(iVar6 + 0x94) + (int)*(char *)(iVar9 + 0x14e);
        iVar8 = *(int *)(param_1 + 0xcc);
        iVar4 = __divsi3(iVar5 * iVar8,10);
        iVar10 = (int)*(char *)(iVar6 + 0x95) + (int)*(char *)(iVar9 + 0x14f);
        iVar9 = __divsi3(iVar10 * iVar8,10);
        drawUnitImg(*(undefined4 *)(local_70 + *(char *)(iVar6 + 0x98) * 4 + 4),
                    param_2 + iVar5 + iVar4,param_3 + iVar10 + iVar9,(int)*(char *)(param_1 + 0xc9),
                    iVar8);
      }
      if (local_4c != 0) {
        iVar9 = iVar2 + param_6 * 0x13;
        iVar5 = local_6c + param_4 * 3;
        iVar4 = local_70 + param_5 * 5;
        local_84 = (int)*(char *)(iVar9 + 0x14e) + (int)*(char *)(iVar5 + 0x34) +
                   (int)*(char *)(iVar4 + 0x96);
        iVar6 = *(int *)(param_1 + 0xcc);
        local_80 = __divsi3(local_84 * iVar6,10);
        iVar8 = (int)*(char *)(iVar9 + 0x14f) + (int)*(char *)(iVar5 + 0x35) +
                (int)*(char *)(iVar4 + 0x97);
        iVar9 = __divsi3(iVar8 * iVar6,10);
        uVar7 = *(undefined4 *)(local_6c + *(char *)(iVar5 + 0x36) * 4 + 4);
LAB_00055d02:
        drawUnitImg(uVar7,param_2 + local_84 + local_80,param_3 + iVar8 + iVar9,
                    (int)*(char *)(param_1 + 0xc9),iVar6);
      }
      break;
    case 1:
      iVar6 = iVar2 + param_6 * 0x13;
      cVar1 = *(char *)(iVar6 + 0x14c);
      iVar8 = *(int *)(param_1 + 0xcc);
      iVar4 = __divsi3(cVar1 * iVar8,10);
      iVar5 = (int)*(char *)(iVar6 + DAT_00055be8 + 4);
      iVar9 = __divsi3(iVar5 * iVar8,10);
      drawUnitImg(*(undefined4 *)(iVar2 + *(char *)(iVar6 + 0x15e) * 4 + 4),param_2 + cVar1 + iVar4,
                  param_3 + iVar5 + iVar9,(int)*(char *)(param_1 + 0xc9),iVar8);
      if (local_30 != 0) {
        iVar10 = local_54 + param_12 * 3;
        iVar8 = *(int *)(param_1 + 0xcc);
        iVar5 = (int)*(char *)(iVar10 + 0x11c) + (int)*(char *)(iVar6 + 0x15a);
        iVar4 = __divsi3(iVar5 * iVar8,10);
        iVar6 = (int)*(char *)(iVar10 + DAT_00055bec + 4) + (int)*(char *)(iVar6 + 0x15b);
        iVar9 = __divsi3(iVar6 * iVar8,10);
        drawUnitImg(*(undefined4 *)(local_54 + *(char *)(iVar10 + 0x11e) * 4 + 4),
                    param_2 + iVar5 + iVar4,param_3 + iVar6 + iVar9,(int)*(char *)(param_1 + 0xc9),
                    iVar8);
      }
      if (local_2c != 0) {
        iVar6 = local_50 + param_13 * 3;
        iVar9 = iVar2 + param_6 * 0x13;
        iVar5 = (int)*(char *)(iVar6 + 0x11c) + (int)*(char *)(iVar9 + 0x15c);
        iVar8 = *(int *)(param_1 + 0xcc);
        iVar4 = __divsi3(iVar5 * iVar8,10);
        iVar10 = (int)*(char *)(iVar6 + DAT_00055bec + 4) + (int)*(char *)(iVar9 + 0x15d);
        iVar9 = __divsi3(iVar10 * iVar8,10);
        drawUnitImg(*(undefined4 *)(local_50 + *(char *)(iVar6 + 0x11e) * 4 + 4),
                    param_2 + iVar5 + iVar4,param_3 + iVar10 + iVar9,(int)*(char *)(param_1 + 0xc9),
                    iVar8);
      }
      if (local_3c != 0) {
        iVar4 = local_60 + param_9 * 3;
        iVar9 = iVar2 + param_6 * 0x13;
        local_84 = (int)*(char *)(iVar4 + 0x58) + (int)*(char *)(iVar9 + 0x154);
        iVar6 = *(int *)(param_1 + 0xcc);
        local_80 = __divsi3(local_84 * iVar6,10);
        iVar8 = (int)*(char *)(iVar4 + 0x59) + (int)*(char *)(iVar9 + 0x155);
        iVar9 = __divsi3(iVar8 * iVar6,10);
        iVar5 = (int)*(char *)(iVar4 + 0x5a) << 2;
        iVar4 = local_60;
LAB_00055cfa:
        uVar7 = *(undefined4 *)(iVar4 + iVar5 + 4);
        goto LAB_00055d02;
      }
      break;
    case 2:
      if (local_38 != 0) {
        iVar6 = local_5c + param_10 * 3;
        iVar9 = iVar2 + param_6 * 0x13;
        iVar5 = (int)*(char *)(iVar6 + 0xcc) + (int)*(char *)(iVar9 + 0x156);
        iVar8 = *(int *)(param_1 + 0xcc);
        iVar4 = __divsi3(iVar5 * iVar8,10);
        iVar10 = (int)*(char *)(iVar6 + 0xcd) + (int)*(char *)(iVar9 + 0x157);
        iVar9 = __divsi3(iVar10 * iVar8,10);
        drawUnitImg(*(undefined4 *)(local_5c + *(char *)(iVar6 + 0xce) * 4 + 4),
                    param_2 + iVar5 + iVar4,param_3 + iVar10 + iVar9,(int)*(char *)(param_1 + 0xc9),
                    iVar8);
      }
      if (local_44 != 0) {
        iVar4 = local_68 + param_7 * 3;
        iVar9 = iVar2 + param_6 * 0x13;
        local_84 = (int)*(char *)(iVar4 + 0x124) + (int)*(char *)(iVar9 + 0x150);
        iVar6 = *(int *)(param_1 + 0xcc);
        local_80 = __divsi3(local_84 * iVar6,10);
        iVar8 = (int)*(char *)(iVar4 + DAT_00055bf0 + 4) + (int)*(char *)(iVar9 + 0x151);
        iVar9 = __divsi3(iVar8 * iVar6,10);
        iVar5 = (int)*(char *)(iVar4 + 0x126) << 2;
        iVar4 = local_68;
        goto LAB_00055cfa;
      }
      break;
    case 3:
      if (local_34 != 0) {
        iVar6 = local_58 + param_11 * 3;
        iVar9 = iVar2 + param_6 * 0x13;
        iVar5 = (int)*(char *)(iVar6 + 0xcc) + (int)*(char *)(iVar9 + 0x158);
        iVar8 = *(int *)(param_1 + 0xcc);
        iVar4 = __divsi3(iVar5 * iVar8,10);
        iVar10 = (int)*(char *)(iVar6 + 0xcd) + (int)*(char *)(iVar9 + 0x159);
        iVar9 = __divsi3(iVar10 * iVar8,10);
        drawUnitImg(*(undefined4 *)(local_58 + *(char *)(iVar6 + 0xce) * 4 + 4),
                    param_2 + iVar5 + iVar4,param_3 + iVar10 + iVar9,(int)*(char *)(param_1 + 0xc9),
                    iVar8);
      }
      if (local_40 != 0) {
        iVar4 = local_64 + param_8 * 3;
        iVar9 = iVar2 + param_6 * 0x13;
        local_84 = (int)*(char *)(iVar4 + 0xc4) + (int)*(char *)(iVar9 + 0x152);
        iVar6 = *(int *)(param_1 + 0xcc);
        local_80 = __divsi3(local_84 * iVar6,10);
        iVar8 = (int)*(char *)(iVar4 + 0xc5) + (int)*(char *)(iVar9 + 0x153);
        iVar9 = __divsi3(iVar8 * iVar6,10);
        iVar5 = (int)*(char *)(iVar4 + 0xc6) << 2;
        iVar4 = local_64;
        goto LAB_00055cfa;
      }
    }
    local_24 = local_24 + 1;
    if (local_24 == 4) {
      return;
    }
  } while( true );
}

