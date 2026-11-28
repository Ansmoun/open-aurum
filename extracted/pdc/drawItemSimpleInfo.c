// drawItemSimpleInfo @ 0003e0ec

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003e4cc) */
/* WARNING: Removing unreachable block (ram,0x0003e4cc) */

void drawItemSimpleInfo(short *param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  char *pcVar3;
  undefined4 uVar4;
  short *__src;
  char *param1;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  short sVar9;
  int iVar10;
  int iVar11;
  char cVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  char *__dest;
  short *local_6c;
  int local_68;
  int local_60;
  short *local_5c;
  short *local_50;
  int local_40;
  int local_3c;
  
  uVar2 = getItemStrColor((int)(char)param_1[9]);
  local_68 = getDrawItemInfoStartY();
  iVar16 = DAT_0003e3d8 + 0x3e10e;
  if (param_4 == 0) {
    local_3c = 0xac;
    local_40 = 3;
  }
  else {
    local_3c = 0xe0;
    local_40 = 6;
  }
  GL_SetFontType(2);
  drawButtonInfoWindow(param_2,param_3,param_4);
  GRP_SetColor(DAT_0003e3dc);
  GRP_DrawBox(param_2 + 9,param_3 + 0x36,0x106,local_3c + -0x5e,0,2);
  GRP_DrawBox(param_2 + 10,param_3 + 0x37,0x104,local_3c + -0x60,0,2);
  iVar10 = *(int *)(iVar16 + DAT_0003e3e0);
  GRP_DrawImage(*(undefined4 *)(iVar10 + 0x8c),param_2 + 0xc,param_3 + 0x16,0,0);
  iVar17 = *(int *)(iVar16 + DAT_0003e3e4);
  iVar5 = *(int *)(iVar16 + DAT_0003e3e8);
  iVar11 = iVar5 + *param_1 * 9;
  iVar6 = *(char *)(iVar11 + 3) * 0x12;
  GRP_DrawSubImage(param_2 + 0xf,param_3 + 0x18,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar11 + 8) * 4 + iVar17),iVar6,0,0,0);
  GRP_SetColor(uVar2);
  sVar9 = param_1[6];
  __dest = *(char **)(iVar16 + DAT_0003e3ec);
  if ((char)sVar9 < 1) {
    iVar11 = checkPackageItem((int)*param_1);
    if (iVar11 == 0) {
      __src = param_1 + 0x15;
    }
    else {
      __src = (short *)(*param_1 * 0x2d + *(int *)(iVar16 + DAT_0003e3f4));
    }
    strcpy(__dest,(char *)__src);
  }
  else {
    pcVar3 = (char *)getLocalizedString(param_1 + 0x15);
    sprintf(__dest,(char *)(DAT_0003e3f0 + 0x3e1f2),(int)(char)sVar9,pcVar3);
  }
  uVar4 = getLocalizedString(__dest);
  iVar11 = GL_GetStringWidth(uVar4,2,0);
  if (iVar11 < 0xe2) {
    GL_DrawString(__dest,param_2 + 0x2d,param_3 + 0x19,0);
  }
  else {
    iVar6 = 0;
    drawSimpleText(__dest,param_2 + 0x2d,param_3 + 0xf,0xe1,5,0,uVar2);
  }
  GRP_SetColor(DAT_0003e3f8);
  iVar13 = param_2 + 0x14;
  GL_SetClip(iVar13,param_3 + 0x3e,0x104,local_40 * 0x14);
  GL_SetFontType(1);
  strcpy(__dest,(char *)(*(char *)(iVar5 + *param_1 * 9) * 0x1d + *(int *)(iVar16 + DAT_0003e3fc)));
  iVar14 = param_2 + 0x104;
  GL_DrawString(__dest,iVar14,param_3 + local_68,2);
  iVar11 = checkEquipItem((int)*(char *)(iVar5 + *param_1 * 9));
  if (iVar11 == 0) {
    local_60 = 2;
    if ((short *)**(undefined4 **)(iVar16 + DAT_0003e9d0) != (short *)0x0) {
      iVar5 = checkPackageItem((int)*(short *)**(undefined4 **)(iVar16 + DAT_0003e9d0));
      if (iVar5 == 0) {
        iVar5 = 0;
        if (DAT_0003e9d4 < *param_1) {
          iVar5 = *param_1 + DAT_0003e9b4;
        }
        drawSimpleText(iVar5 * 0x99 + *(int *)(iVar16 + DAT_0003e9d8),iVar13,
                       param_3 + local_68 + 0x14,0xf0,5,0,uVar2);
        local_60 = 2;
      }
      else {
        uVar4 = getPackageItemExplanation(param_1);
        drawSimpleText(uVar4,iVar13,param_3 + local_68 + 0x14,0xf0,5,0,uVar2);
      }
    }
    goto LAB_0003e902;
  }
  iVar11 = *(int *)(iVar16 + DAT_0003e400);
  iVar7 = iVar11 + *param_1 * 0x1a;
  if (*(short *)(iVar7 + 0xc) == 3) {
    uVar4 = getLocalizedString(DAT_0003e414 + 0x3e344);
    iVar7 = (int)param_1[0xb];
    sVar9 = param_1[10];
    pcVar3 = (char *)(DAT_0003e418 + 0x3e356);
LAB_0003e358:
    sprintf(__dest,pcVar3,uVar4,(int)sVar9,iVar7,iVar6);
  }
  else {
    iVar6 = *(int *)(iVar16 + DAT_0003e404) + *(short *)(iVar7 + 8) * 0x29;
    if (*(char *)(iVar5 + *param_1 * 9) == '\t') {
      uVar4 = getLocalizedString(iVar6);
      sVar9 = param_1[10];
      iVar7 = getLocalizedString(DAT_0003e408 + 0x3e310);
      iVar6 = (int)param_1[0xb];
      pcVar3 = (char *)(DAT_0003e40c + 0x3e324);
      goto LAB_0003e358;
    }
    pcVar3 = (char *)getLocalizedString(iVar6);
    sprintf(__dest,(char *)(DAT_0003e410 + 0x3e338),pcVar3,(int)param_1[10]);
  }
  GL_DrawString(__dest,iVar13,param_3 + local_68,0);
  strcpy(__dest,(char *)((char)param_1[9] * 0x10 + *(int *)(iVar16 + DAT_0003e41c)));
  iVar6 = param_3 + local_68 + 0x14;
  GL_DrawString(__dest,iVar14,iVar6,2);
  if (*(byte *)(iVar5 + *param_1 * 9) < 0xe) {
    uVar8 = 1 << (uint)*(byte *)(iVar5 + *param_1 * 9);
    if ((DAT_0003e420 & uVar8) == 0) {
      if ((uVar8 & 0x3e00) == 0) {
        if ((uVar8 & 0xf0) == 0) goto LAB_0003e430;
        iVar7 = DAT_0003e428 + 0x3e3cc;
      }
      else {
        iVar7 = DAT_0003e42c + 0x3e3d6;
      }
    }
    else {
      iVar7 = DAT_0003e424 + 0x3e3c2;
    }
  }
  else {
LAB_0003e430:
    iVar7 = DAT_0003e71c + 0x3e436;
  }
  GL_DrawString(iVar7,iVar13,iVar6,0);
  local_68 = local_68 + 0x28;
  GRP_SetColor(DAT_0003e720);
  if (*(short *)(**(int **)(iVar16 + DAT_0003e724) + 0x90) < param_1[8]) {
    GRP_SetColor(0xff0000);
  }
  GL_SetFontType(1);
  pcVar3 = (char *)getLocalizedString(DAT_0003e728 + 0x3e472);
  sprintf(__dest,(char *)(DAT_0003e72c + 0x3e480),pcVar3,(int)param_1[8]);
  GL_DrawString(__dest,iVar13,param_3 + local_68,0);
  if (*(short *)(iVar11 + *param_1 * 0x1a) < 0) goto LAB_0003e538;
  iVar6 = equiplimitvalue((int)*param_1,(int)param_1[8]);
  GRP_SetColor(DAT_0003e720);
  switch(*(undefined2 *)(iVar11 + *param_1 * 0x1a)) {
  case 0x19:
    iVar7 = DAT_0003e730;
    goto LAB_0003e4ee;
  case 0x1a:
    iVar7 = (int)**(short **)(iVar16 + DAT_0003e734);
    break;
  case 0x1b:
    iVar7 = (int)**(short **)(iVar16 + DAT_0003e738);
    break;
  case 0x1c:
    iVar7 = DAT_0003e73c;
LAB_0003e4ee:
    iVar7 = (int)**(short **)(iVar16 + iVar7);
    break;
  default:
    goto switchD_0003e4cc_default;
  }
  if (iVar7 < iVar6) {
    GRP_SetColor(0xff0000);
  }
switchD_0003e4cc_default:
  pcVar3 = (char *)getLocalizedString(DAT_0003e740 + 0x3e506);
  sprintf(__dest,(char *)(DAT_0003e744 + 0x3e51a),pcVar3,
          (char *)(*(short *)(iVar11 + *param_1 * 0x1a) * 0x29 + *(int *)(iVar16 + DAT_0003e748)),
          iVar6);
  GL_DrawString(__dest,iVar14,param_3 + local_68,2);
LAB_0003e538:
  iVar6 = 0;
  cVar12 = '\0';
  do {
    if (*(char *)((int)param_1 + iVar6 + 0x18) != -1) {
      cVar12 = cVar12 + '\x01';
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 != 5);
  GRP_SetColor(uVar2);
  local_60 = 3;
  if (cVar12 != '\0') {
    local_6c = (short *)0x0;
    local_5c = param_1;
    do {
      local_68 = local_68 + 0x14;
      cVar1 = *(char *)((int)param_1 + (int)local_6c + 0x18);
      local_60 = (int)local_6c + 4;
      if (cVar1 == '\x1d') {
        pcVar3 = (char *)getLocalizedString(local_5c[0xf] * 0x27 + *(int *)(iVar16 + DAT_0003e74c));
        sprintf(__dest,(char *)(DAT_0003e750 + 0x3e5a4),pcVar3);
      }
      else {
        pcVar3 = (char *)getLocalizedString(cVar1 * 0x29 + *(int *)(iVar16 + DAT_0003e748));
        sprintf(__dest,(char *)(DAT_0003e754 + 0x3e5c0),pcVar3,(int)local_5c[0xf]);
      }
      GL_DrawString(__dest,iVar13,local_68 + param_3,0);
      local_6c = (short *)((int)local_6c + 1);
      local_5c = local_5c + 1;
    } while ((int)local_6c * 0x1000000 >> 0x18 < (int)cVar12);
  }
  if (*(char *)(iVar5 + *param_1 * 9 + 1) == '\x03') {
    iVar6 = getSetItemTypeId();
    iVar14 = getSetBonusIdx();
    local_6c = (short *)(iVar14 * 8 + 2 + *(int *)(iVar16 + DAT_0003e758));
    local_5c = (short *)local_60;
    iVar7 = *(int *)(iVar16 + DAT_0003e75c);
    while (iVar15 = (iVar14 - local_60) + (int)local_5c,
          iVar15 < iVar14 + *(short *)(iVar7 + iVar6 * 4 + 2) + -1) {
      local_68 = local_68 + 0x14;
      local_5c = (short *)((int)local_5c + 1);
      if (local_6c[1] == 0x1d) {
        sVar9 = *local_6c;
        pcVar3 = (char *)getLocalizedString(local_6c[2] * 0x27 + *(int *)(iVar16 + DAT_0003e74c));
        sprintf(__dest,(char *)(DAT_0003e760 + 0x3e668),(int)sVar9,pcVar3);
      }
      else {
        sVar9 = *local_6c;
        pcVar3 = (char *)getLocalizedString(local_6c[1] * 0x29 + *(int *)(iVar16 + DAT_0003e748));
        iVar15 = getSetBonusValue(iVar15,(int)param_1[8]);
        sprintf(__dest,(char *)(DAT_0003e764 + 0x3e69a),(int)sVar9,pcVar3,iVar15);
      }
      sVar9 = *local_6c;
      iVar15 = equipSetItemTypeCount(iVar6);
      if (iVar15 < sVar9) {
        uVar4 = DAT_0003e768;
      }
      else {
        uVar4 = uVar2;
      }
      GRP_SetColor(uVar4);
      GL_DrawString(__dest,param_2 + 0xf,local_68 + param_3,0);
      local_6c = local_6c + 4;
    }
    local_60 = (int)local_5c;
  }
  if (0 < *(short *)(iVar11 + *param_1 * 0x1a + 0x18)) {
    local_68 = local_68 + param_3 + 0x19;
    local_50 = param_1;
    for (cVar12 = '\0'; cVar12 < (char)param_1[2]; cVar12 = cVar12 + '\x01') {
      local_60 = local_60 + 1;
      GRP_DrawImage(*(undefined4 *)(iVar10 + 0xc4),iVar13,local_68 + -5,0,0);
      if (local_50[3] < 0) {
        GRP_SetColor(DAT_0003e9c8);
        pcVar3 = (char *)(DAT_0003e9cc + 0x3e862);
      }
      else {
        iVar6 = iVar5 + local_50[3] * 9;
        GRP_DrawSubImage(param_2 + 0x1e,local_68 + 5,0x12,0x12,
                         *(undefined4 *)(iVar17 + *(char *)(iVar6 + 8) * 4),
                         *(char *)(iVar6 + 3) * 0x12,0,4,0);
        sVar9 = local_50[3] + (short)DAT_0003e9b4;
        iVar6 = getWeaponItemType((int)*param_1);
        if (iVar6 == 0) {
          iVar11 = *(int *)(iVar16 + DAT_0003e9b8);
          iVar6 = sVar9 * 8;
          pcVar3 = (char *)getLocalizedString(*(short *)(iVar6 + iVar11) * 0x29 +
                                              *(int *)(iVar16 + DAT_0003e9bc));
          param1 = (char *)(DAT_0003e9c0 + 0x3e808);
          sVar9 = *(short *)(iVar11 + iVar6 + 2);
LAB_0003e840:
          sprintf(__dest,param1,pcVar3,(int)sVar9);
        }
        else {
          iVar6 = getWeaponItemType((int)*param_1);
          if (iVar6 == 1) {
            iVar6 = *(int *)(iVar16 + DAT_0003e9b8) + sVar9 * 8;
            pcVar3 = (char *)getLocalizedString(*(short *)(iVar6 + 4) * 0x29 +
                                                *(int *)(iVar16 + DAT_0003e9bc));
            sVar9 = *(short *)(iVar6 + 6);
            param1 = (char *)(DAT_0003e9c4 + 0x3e842);
            goto LAB_0003e840;
          }
        }
        pcVar3 = __dest;
      }
      GL_DrawString(pcVar3,param_2 + 0x37,local_68,0);
      local_68 = local_68 + 0x14;
      local_50 = local_50 + 1;
    }
  }
LAB_0003e902:
  setItemInfoTotalLine(local_60);
  if ((local_40 < local_60) && ((**(uint **)(iVar16 + DAT_0003e9dc) & 6) == 0)) {
    iVar5 = getDrawItemInfoStartY();
    if (iVar5 < 0x3e) {
      GRP_SetScale(0xfffffffb);
      GRP_DrawSubImageEX(param_2 + 0x8c,param_3 + 0x3b,0x2e,0x23,*(undefined4 *)(iVar10 + 0x68),0,0,
                         1,7,1);
    }
    if ((local_40 - local_60) * 0x14 + 0x3e < iVar5) {
      GRP_SetScale(0xfffffffb);
      GRP_DrawSubImageEX(param_2 + 0x8c,param_3 + 0x36 + local_3c + -99,0x2e,0x23,
                         *(undefined4 *)(iVar10 + 0x6c),0,0,7,7,1);
    }
    GRP_SetScale(0);
  }
  GL_SetClip(0,0,**(undefined4 **)(iVar16 + DAT_0003e9e0),**(undefined4 **)(iVar16 + DAT_0003e9e4));
  return;
}

