// drawNormalSizeUnit @ 00054d50

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00054ff2) */
/* WARNING: Removing unreachable block (ram,0x00054ff2) */

void drawNormalSizeUnit(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                       int param_7,int param_8,int param_9,int param_10,int param_11,int param_12,
                       int param_13,int param_14)

{
  undefined4 uVar1;
  int iVar2;
  int extraout_r2;
  int extraout_r2_00;
  char cVar3;
  int iVar4;
  int extraout_r3;
  int extraout_r3_00;
  int extraout_r3_01;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_78;
  undefined4 local_74;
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
  
  iVar2 = (int)*(short *)(param_1 + 8);
  iVar4 = DAT_00055000 + 0x54d66;
  if (iVar2 < 0) {
    FUN_000554ae();
    iVar2 = extraout_r2;
    iVar4 = extraout_r3;
  }
  iVar2 = iVar2 * 4;
  iVar8 = *(int *)(iVar2 + *(int *)(iVar4 + DAT_00055004));
  if (iVar8 == 0) {
    FUN_000554ae();
    iVar2 = extraout_r2_00;
    iVar4 = extraout_r3_00;
  }
  if (*(char *)(*(int *)(iVar4 + DAT_00055008) +
               (int)*(short *)(iVar2 + *(int *)(iVar4 + DAT_0005500c))) <= param_6) {
    FUN_000554ae();
    iVar4 = extraout_r3_01;
  }
  iVar2 = (int)*(char *)(param_1 + 7);
  if (iVar2 < 0) {
    local_4c = 0;
    local_78 = 0;
  }
  else {
    local_78 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055010));
    local_4c = local_78;
    if (local_78 != 0) {
      if (param_5 < *(char *)(*(int *)(iVar4 + DAT_00055018) +
                             (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055014)))) {
        local_4c = 1;
      }
      else {
        local_4c = 0;
        local_78 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 6);
  if (iVar2 < 0) {
    local_50 = 0;
    local_70 = 0;
  }
  else {
    local_70 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_0005501c));
    local_50 = local_70;
    if (local_70 != 0) {
      if (param_4 < *(char *)(*(int *)(iVar4 + DAT_00055024) +
                             (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055020)))) {
        local_50 = 1;
      }
      else {
        local_50 = 0;
        local_70 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 0xc);
  if (iVar2 < 0) {
    local_40 = 0;
    local_64 = 0;
  }
  else {
    local_64 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055028));
    local_40 = local_64;
    if (local_64 != 0) {
      if (param_9 < *(char *)(*(int *)(iVar4 + DAT_00055030) +
                             (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_0005502c)))) {
        local_40 = 1;
      }
      else {
        local_40 = 0;
        local_64 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 0xf);
  if (iVar2 < 0) {
    local_34 = 0;
    local_58 = 0;
  }
  else {
    local_58 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055034));
    local_34 = local_58;
    if (local_58 != 0) {
      if (param_12 <
          *(char *)(*(int *)(iVar4 + DAT_0005503c) +
                   (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055038)))) {
        local_34 = 1;
      }
      else {
        local_34 = 0;
        local_58 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 0x10);
  if (iVar2 < 0) {
    local_30 = 0;
    local_54 = 0;
  }
  else {
    local_54 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055040));
    local_30 = local_54;
    if (local_54 != 0) {
      if (param_13 <
          *(char *)(*(int *)(iVar4 + DAT_00055048) +
                   (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055044)))) {
        local_30 = 1;
      }
      else {
        local_30 = 0;
        local_54 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 10);
  if (iVar2 < 0) {
    local_48 = 0;
    local_6c = 0;
  }
  else {
    local_6c = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_0005504c));
    local_48 = local_6c;
    if (local_6c != 0) {
      if (param_7 < *(char *)(*(int *)(iVar4 + DAT_00055054) +
                             (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055050)))) {
        local_48 = 1;
      }
      else {
        local_48 = 0;
        local_6c = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 0xd);
  if (iVar2 < 0) {
    local_3c = 0;
    local_60 = 0;
  }
  else {
    local_60 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055058));
    local_3c = local_60;
    if (local_60 != 0) {
      if (param_10 <
          *(char *)(*(int *)(iVar4 + DAT_00055060) +
                   (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_0005505c)))) {
        local_3c = 1;
      }
      else {
        local_3c = 0;
        local_60 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 0xb);
  if (iVar2 < 0) {
    local_44 = 0;
    local_68 = 0;
  }
  else {
    local_68 = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055064));
    local_44 = local_68;
    if (local_68 != 0) {
      if (param_8 < *(char *)(*(int *)(iVar4 + DAT_0005506c) +
                             (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055068)))) {
        local_44 = 1;
      }
      else {
        local_44 = 0;
        local_68 = 0;
      }
    }
  }
  iVar2 = (int)*(char *)(param_1 + 0xe);
  if (iVar2 < 0) {
    local_38 = 0;
    local_5c = 0;
  }
  else {
    local_5c = *(int *)(iVar2 * 4 + *(int *)(iVar4 + DAT_00055070));
    local_38 = local_5c;
    if (local_5c != 0) {
      if (param_11 <
          *(char *)(*(int *)(iVar4 + DAT_00055078) +
                   (int)*(char *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00055074)))) {
        local_38 = 1;
      }
      else {
        local_38 = 0;
        local_5c = 0;
      }
    }
  }
  local_2c = 0;
  iVar2 = *(int *)(iVar4 + DAT_0005507c);
  do {
    switch(*(undefined1 *)(param_14 * 4 + iVar2 + local_2c)) {
    case 0:
      if (local_4c != 0) {
        iVar6 = local_78 + param_5 * 5;
        iVar4 = iVar8 + param_6 * 0x13;
        drawUnitImg(*(undefined4 *)(local_78 + *(char *)(iVar6 + 0x98) * 4 + 4),
                    (int)*(char *)(iVar4 + 0x14e) + *(char *)(iVar6 + 0x94) + param_2,
                    param_3 + *(char *)(iVar6 + 0x95) + (int)*(char *)(iVar4 + 0x14f),
                    (int)*(char *)(param_1 + 0xc9),*(undefined4 *)(param_1 + 0xcc));
      }
      if (local_50 != 0) {
        iVar5 = local_70 + param_4 * 3;
        local_74 = *(undefined4 *)(local_70 + *(char *)(iVar5 + 0x36) * 4 + 4);
        iVar6 = param_6 * 0x13 + iVar8;
        iVar7 = local_78 + param_5 * 5;
        iVar4 = param_2 + *(char *)(iVar6 + 0x14e) + (int)*(char *)(iVar5 + 0x34) +
                (int)*(char *)(iVar7 + 0x96);
        iVar7 = (int)*(char *)(iVar5 + 0x35) + *(char *)(iVar6 + DAT_000554b4 + 4) + param_3 +
                (int)*(char *)(iVar7 + 0x97);
        cVar3 = *(char *)(param_1 + 0xc9);
        uVar1 = *(undefined4 *)(param_1 + 0xcc);
LAB_0005549e:
        drawUnitImg(local_74,iVar4,iVar7,(int)cVar3,uVar1);
      }
      break;
    case 1:
      iVar4 = iVar8 + param_6 * 0x13;
      drawUnitImg(*(undefined4 *)(iVar8 + *(char *)(iVar4 + 0x15e) * 4 + 4),
                  param_2 + *(char *)(iVar4 + 0x14c),param_3 + *(char *)(iVar4 + 0x14d),
                  (int)*(char *)(param_1 + 0xc9),*(undefined4 *)(param_1 + 0xcc));
      if (local_34 != 0) {
        iVar6 = local_58 + param_12 * 3;
        drawUnitImg(*(undefined4 *)(local_58 + *(char *)(iVar6 + 0x11e) * 4 + 4),
                    (int)*(char *)(iVar4 + 0x15a) + *(char *)(iVar6 + 0x11c) + param_2,
                    param_3 + *(char *)(iVar6 + 0x11d) + (int)*(char *)(iVar4 + 0x15b),
                    (int)*(char *)(param_1 + 0xc9),*(undefined4 *)(param_1 + 0xcc));
      }
      if (local_30 != 0) {
        iVar6 = local_54 + param_13 * 3;
        iVar4 = iVar8 + param_6 * 0x13;
        drawUnitImg(*(undefined4 *)(local_54 + *(char *)(iVar6 + 0x11e) * 4 + 4),
                    (int)*(char *)(iVar4 + 0x15c) + *(char *)(iVar6 + 0x11c) + param_2,
                    param_3 + *(char *)(iVar6 + 0x11d) + (int)*(char *)(iVar4 + 0x15d),
                    (int)*(char *)(param_1 + 0xc9),*(undefined4 *)(param_1 + 0xcc));
      }
      if (local_40 != 0) {
        iVar7 = local_64 + param_9 * 3;
        local_74 = *(undefined4 *)(local_64 + *(char *)(iVar7 + 0x5a) * 4 + 4);
        iVar6 = iVar8 + param_6 * 0x13;
        iVar4 = (int)*(char *)(iVar6 + 0x154) + *(char *)(iVar7 + 0x58) + param_2;
        iVar7 = param_3 + *(char *)(iVar7 + 0x59);
        iVar6 = iVar6 + 0x52;
LAB_00055482:
        uVar1 = *(undefined4 *)(param_1 + 0xcc);
        iVar7 = iVar7 + *(char *)(iVar6 + 0x103);
        cVar3 = *(char *)(param_1 + 0xc9);
        goto LAB_0005549e;
      }
      break;
    case 2:
      if (local_3c != 0) {
        iVar6 = local_60 + param_10 * 3;
        iVar4 = iVar8 + param_6 * 0x13;
        drawUnitImg(*(undefined4 *)(local_60 + *(char *)(iVar6 + 0xce) * 4 + 4),
                    (int)*(char *)(iVar4 + 0x156) + *(char *)(iVar6 + 0xcc) + param_2,
                    param_3 + *(char *)(iVar6 + 0xcd) + (int)*(char *)(iVar4 + 0x157),
                    (int)*(char *)(param_1 + 0xc9),*(undefined4 *)(param_1 + 0xcc));
      }
      if (local_48 != 0) {
        iVar7 = local_6c + param_7 * 3;
        local_74 = *(undefined4 *)(local_6c + *(char *)(iVar7 + 0x126) * 4 + 4);
        iVar6 = iVar8 + param_6 * 0x13;
        iVar4 = (int)*(char *)(iVar6 + 0x150) + *(char *)(iVar7 + 0x124) + param_2;
        iVar7 = param_3 + *(char *)(iVar7 + 0x125);
        iVar6 = iVar6 + 0x4e;
        goto LAB_00055482;
      }
      break;
    case 3:
      if (local_38 != 0) {
        iVar6 = local_5c + param_11 * 3;
        iVar4 = iVar8 + param_6 * 0x13;
        drawUnitImg(*(undefined4 *)(local_5c + *(char *)(iVar6 + 0xce) * 4 + 4),
                    (int)*(char *)(iVar4 + 0x158) + *(char *)(iVar6 + 0xcc) + param_2,
                    param_3 + *(char *)(iVar6 + 0xcd) + (int)*(char *)(iVar4 + 0x159),
                    (int)*(char *)(param_1 + 0xc9),*(undefined4 *)(param_1 + 0xcc));
      }
      if (local_44 != 0) {
        iVar7 = local_68 + param_8 * 3;
        local_74 = *(undefined4 *)(local_68 + *(char *)(iVar7 + 0xc6) * 4 + 4);
        iVar6 = iVar8 + param_6 * 0x13;
        iVar4 = (int)*(char *)(iVar6 + 0x152) + *(char *)(iVar7 + 0xc4) + param_2;
        iVar7 = param_3 + *(char *)(iVar7 + 0xc5);
        iVar6 = iVar6 + 0x50;
        goto LAB_00055482;
      }
    }
    local_2c = local_2c + 1;
    if (local_2c == 4) {
      return;
    }
  } while( true );
}

