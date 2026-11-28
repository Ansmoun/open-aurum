// drawItemSimpleInfo2 @ 0003e9e8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003edfa) */
/* WARNING: Removing unreachable block (ram,0x0003edfa) */

void drawItemSimpleInfo2(short *param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  short *__src;
  char *param1;
  int iVar7;
  int iVar8;
  uint uVar9;
  char cVar10;
  short sVar11;
  int iVar12;
  int iVar13;
  char cVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  char *__dest;
  int local_68;
  short *local_64;
  short *local_5c;
  int local_58;
  short *local_48;
  int local_3c;
  int local_38;
  
  uVar2 = getItemStrColor((int)(char)param_1[9]);
  local_68 = getDrawItemInfoStartY2();
  iVar17 = DAT_0003ecf8 + 0x3ea0a;
  if (param_4 == 0) {
    local_38 = 0xac;
    local_3c = 3;
  }
  else {
    local_38 = 0x108;
    local_3c = 6;
  }
  GL_SetFontType(2);
  if (**(int **)(iVar17 + DAT_0003ecfc) == 0) {
    drawButtonInfoWindow2(param_2,param_3,param_4);
  }
  GRP_SetColor(DAT_0003ed00);
  GRP_DrawBox(param_2 + 9,param_3 + 0x36,0xca,local_38 + -0x79,0,2);
  iVar3 = param_2 + 10;
  GRP_DrawBox(iVar3,param_3 + 0x37,200,local_38 + -0x7b,0,2);
  iVar12 = *(int *)(iVar17 + DAT_0003ed04);
  GRP_DrawImage(*(undefined4 *)(iVar12 + 0x8c),param_2 + 0xc,param_3 + 0x16,0,0);
  iVar18 = *(int *)(iVar17 + DAT_0003ed08);
  iVar7 = *(int *)(iVar17 + DAT_0003ed0c);
  iVar13 = iVar7 + *param_1 * 9;
  GRP_DrawSubImage(param_2 + 0xf,param_3 + 0x18,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar13 + 8) * 4 + iVar18),*(char *)(iVar13 + 3) * 0x12,
                   0,0,0);
  GRP_SetColor(uVar2);
  sVar11 = param_1[6];
  __dest = *(char **)(iVar17 + DAT_0003ed10);
  if ((char)sVar11 < 1) {
    iVar13 = checkPackageItem((int)*param_1);
    if (iVar13 == 0) {
      __src = param_1 + 0x15;
    }
    else {
      __src = (short *)(*param_1 * 0x2d + *(int *)(iVar17 + DAT_0003ed18));
    }
    strcpy(__dest,(char *)__src);
  }
  else {
    pcVar4 = (char *)getLocalizedString(param_1 + 0x15);
    sprintf(__dest,(char *)(DAT_0003ed14 + 0x3eaf6),(int)(char)sVar11,pcVar4);
  }
  uVar5 = getLocalizedString(__dest);
  iVar13 = GL_GetStringWidth(uVar5,2,0);
  if (iVar13 < 0xa6) {
    GL_DrawString(__dest,param_2 + 0x2d,param_3 + 0x19,0);
  }
  else {
    drawSimpleText(__dest,param_2 + 0x2d,param_3 + 0xf,0xa5,5,0,uVar2);
  }
  GRP_SetColor(DAT_0003ed1c);
  GL_SetClip(iVar3,param_3 + 0x3e,0x104,local_3c * 0x14);
  GL_SetFontType(1);
  strcpy(__dest,(char *)(*(char *)(iVar7 + *param_1 * 9) * 0x1d + *(int *)(iVar17 + DAT_0003ed20)));
  iVar15 = param_2 + 0xd2;
  GL_DrawString(__dest,iVar15,param_3 + local_68,2);
  iVar13 = checkEquipItem((int)*(char *)(iVar7 + *param_1 * 9));
  if (iVar13 == 0) {
    local_58 = 2;
    if ((short *)**(undefined4 **)(iVar17 + DAT_0003f300) != (short *)0x0) {
      iVar7 = checkPackageItem((int)*(short *)**(undefined4 **)(iVar17 + DAT_0003f300));
      if (iVar7 == 0) {
        iVar7 = 0;
        if (DAT_0003f304 < *param_1) {
          iVar7 = *param_1 + DAT_0003f2e4;
        }
        drawSimpleText(iVar7 * 0x99 + *(int *)(iVar17 + DAT_0003f308),iVar3,
                       param_3 + local_68 + 0x14,200,5,0,uVar2);
        local_58 = 2;
      }
      else {
        uVar5 = getPackageItemExplanation(param_1);
        drawSimpleText(uVar5,iVar3,param_3 + local_68 + 0x14,200,5,0,uVar2);
      }
    }
    goto LAB_0003f23a;
  }
  iVar13 = *(int *)(iVar17 + DAT_0003ed24);
  iVar8 = iVar13 + *param_1 * 0x1a;
  if (*(short *)(iVar8 + 0xc) == 3) {
    pcVar4 = (char *)getLocalizedString(DAT_0003ed3c + 0x3ec5a);
    sprintf(__dest,(char *)(DAT_0003ed40 + 0x3ec6c),pcVar4,(int)param_1[10],(int)param_1[0xb]);
LAB_0003ec72:
    iVar8 = 1;
  }
  else {
    iVar8 = *(int *)(iVar17 + DAT_0003ed28) + *(short *)(iVar8 + 8) * 0x29;
    if (*(char *)(iVar7 + *param_1 * 9) != '\t') {
      pcVar4 = (char *)getLocalizedString(iVar8);
      sprintf(__dest,(char *)(DAT_0003ed38 + 0x3ec4e),pcVar4,(int)param_1[10]);
      goto LAB_0003ec72;
    }
    pcVar4 = (char *)getLocalizedString(iVar8);
    sprintf(__dest,(char *)(DAT_0003ed2c + 0x3ec0c),pcVar4,(int)param_1[10]);
    GL_DrawString(__dest,iVar3,param_3 + local_68,0);
    local_68 = local_68 + 0x14;
    pcVar4 = (char *)getLocalizedString(DAT_0003ed30 + 0x3ec26);
    sprintf(__dest,(char *)(DAT_0003ed34 + 0x3ec36),pcVar4,(int)param_1[0xb]);
    iVar8 = 2;
  }
  GL_DrawString(__dest,iVar3,param_3 + local_68,0);
  strcpy(__dest,(char *)((char)param_1[9] * 0x10 + *(int *)(iVar17 + DAT_0003ed44)));
  iVar16 = param_3 + local_68 + 0x14;
  GL_DrawString(__dest,iVar15,iVar16,2);
  if (*(byte *)(iVar7 + *param_1 * 9) < 0xe) {
    uVar9 = 1 << (uint)*(byte *)(iVar7 + *param_1 * 9);
    if ((DAT_0003ed48 & uVar9) == 0) {
      if ((uVar9 & 0x3e00) == 0) {
        if ((uVar9 & 0xf0) == 0) goto LAB_0003ed58;
        iVar6 = DAT_0003ed50 + 0x3ecea;
      }
      else {
        iVar6 = DAT_0003ed54 + 0x3ecf4;
      }
    }
    else {
      iVar6 = DAT_0003ed4c + 0x3ece0;
    }
  }
  else {
LAB_0003ed58:
    iVar6 = DAT_0003f054 + 0x3ed5e;
  }
  GL_DrawString(iVar6,iVar3,iVar16,0);
  local_68 = local_68 + 0x28;
  local_58 = iVar8 + 2;
  GRP_SetColor(DAT_0003f058);
  if (*(short *)(**(int **)(iVar17 + DAT_0003f05c) + 0x90) < param_1[8]) {
    GRP_SetColor(0xff0000);
  }
  GL_SetFontType(1);
  pcVar4 = (char *)getLocalizedString(DAT_0003f060 + 0x3eda0);
  sprintf(__dest,(char *)(DAT_0003f064 + 0x3edae),pcVar4,(int)param_1[8]);
  GL_DrawString(__dest,iVar3,param_3 + local_68,0);
  if (*(short *)(iVar13 + *param_1 * 0x1a) < 0) goto LAB_0003ee68;
  iVar16 = equiplimitvalue((int)*param_1,(int)param_1[8]);
  GRP_SetColor(DAT_0003f058);
  switch(*(undefined2 *)(iVar13 + *param_1 * 0x1a)) {
  case 0x19:
    iVar6 = DAT_0003f068;
    goto LAB_0003ee1c;
  case 0x1a:
    iVar6 = (int)**(short **)(iVar17 + DAT_0003f06c);
    break;
  case 0x1b:
    iVar6 = (int)**(short **)(iVar17 + DAT_0003f070);
    break;
  case 0x1c:
    iVar6 = DAT_0003f074;
LAB_0003ee1c:
    iVar6 = (int)**(short **)(iVar17 + iVar6);
    break;
  default:
    goto switchD_0003edfa_default;
  }
  if (iVar6 < iVar16) {
    GRP_SetColor(0xff0000);
  }
switchD_0003edfa_default:
  pcVar4 = (char *)getLocalizedString(DAT_0003f078 + 0x3ee34);
  sprintf(__dest,(char *)(DAT_0003f07c + 0x3ee4e),pcVar4,
          (char *)(*(short *)(iVar13 + *param_1 * 0x1a) * 0x29 + *(int *)(iVar17 + DAT_0003f080)),
          iVar16);
  GL_DrawString(__dest,iVar15,param_3 + local_68,2);
LAB_0003ee68:
  iVar15 = 0;
  cVar14 = '\0';
  do {
    if (*(char *)((int)param_1 + iVar15 + 0x18) != -1) {
      cVar14 = cVar14 + '\x01';
    }
    iVar15 = iVar15 + 1;
  } while (iVar15 != 5);
  GRP_SetColor(uVar2);
  if (cVar14 != '\0') {
    cVar10 = '\0';
    local_5c = param_1;
    do {
      local_68 = local_68 + 0x14;
      local_58 = local_58 + 1;
      cVar1 = *(char *)((int)param_1 + (local_58 - iVar8) + 0x15);
      if (cVar1 == '\x1d') {
        pcVar4 = (char *)getLocalizedString(local_5c[0xf] * 0x27 + *(int *)(iVar17 + DAT_0003f084));
        sprintf(__dest,(char *)(DAT_0003f088 + 0x3eed6),pcVar4);
      }
      else {
        pcVar4 = (char *)getLocalizedString(cVar1 * 0x29 + *(int *)(iVar17 + DAT_0003f080));
        sprintf(__dest,(char *)(DAT_0003f08c + 0x3eef2),pcVar4,(int)local_5c[0xf]);
      }
      GL_DrawString(__dest,iVar3,local_68 + param_3,0);
      cVar10 = cVar10 + '\x01';
      local_5c = local_5c + 1;
    } while (cVar10 < cVar14);
  }
  if (*(char *)(iVar7 + *param_1 * 9 + 1) == '\x03') {
    iVar15 = getSetItemTypeId();
    iVar8 = getSetBonusIdx();
    local_64 = (short *)(iVar8 * 8 + 2 + *(int *)(iVar17 + DAT_0003f090));
    local_5c = (short *)local_58;
    iVar16 = *(int *)(iVar17 + DAT_0003f094);
    while (iVar6 = (iVar8 - local_58) + (int)local_5c,
          iVar6 < iVar8 + *(short *)(iVar16 + iVar15 * 4 + 2) + -1) {
      local_68 = local_68 + 0x14;
      local_5c = (short *)((int)local_5c + 1);
      if (local_64[1] == 0x1d) {
        sVar11 = *local_64;
        pcVar4 = (char *)getLocalizedString(local_64[2] * 0x27 + *(int *)(iVar17 + DAT_0003f084));
        sprintf(__dest,(char *)(DAT_0003f098 + 0x3ef9e),(int)sVar11,pcVar4);
      }
      else {
        sVar11 = *local_64;
        pcVar4 = (char *)getLocalizedString(local_64[1] * 0x29 + *(int *)(iVar17 + DAT_0003f080));
        iVar6 = getSetBonusValue(iVar6,(int)param_1[8]);
        sprintf(__dest,(char *)(DAT_0003f09c + 0x3efd0),(int)sVar11,pcVar4,iVar6);
      }
      sVar11 = *local_64;
      iVar6 = equipSetItemTypeCount(iVar15);
      if (iVar6 < sVar11) {
        uVar5 = DAT_0003f0a0;
      }
      else {
        uVar5 = uVar2;
      }
      GRP_SetColor(uVar5);
      GL_DrawString(__dest,param_2 + 5,local_68 + param_3,0);
      local_64 = local_64 + 4;
    }
    local_58 = (int)local_5c;
  }
  if (0 < *(short *)(iVar13 + *param_1 * 0x1a + 0x18)) {
    local_68 = local_68 + param_3 + 0x19;
    local_48 = param_1;
    for (cVar14 = '\0'; cVar14 < (char)param_1[2]; cVar14 = cVar14 + '\x01') {
      local_58 = local_58 + 1;
      GRP_DrawImage(*(undefined4 *)(iVar12 + 0xc4),iVar3,local_68 + -5,0,0);
      if (local_48[3] < 0) {
        GRP_SetColor(DAT_0003f2f8);
        pcVar4 = (char *)(DAT_0003f2fc + 0x3f19a);
      }
      else {
        iVar13 = iVar7 + local_48[3] * 9;
        GRP_DrawSubImage(param_2 + 0x14,local_68 + 5,0x12,0x12,
                         *(undefined4 *)(iVar18 + *(char *)(iVar13 + 8) * 4),
                         *(char *)(iVar13 + 3) * 0x12,0,4,0);
        sVar11 = local_48[3] + (short)DAT_0003f2e4;
        iVar13 = getWeaponItemType((int)*param_1);
        if (iVar13 == 0) {
          iVar15 = *(int *)(iVar17 + DAT_0003f2e8);
          iVar13 = sVar11 * 8;
          pcVar4 = (char *)getLocalizedString(*(short *)(iVar13 + iVar15) * 0x29 +
                                              *(int *)(iVar17 + DAT_0003f2ec));
          param1 = (char *)(DAT_0003f2f0 + 0x3f140);
          sVar11 = *(short *)(iVar15 + iVar13 + 2);
LAB_0003f178:
          sprintf(__dest,param1,pcVar4,(int)sVar11);
        }
        else {
          iVar13 = getWeaponItemType((int)*param_1);
          if (iVar13 == 1) {
            iVar13 = *(int *)(iVar17 + DAT_0003f2e8) + sVar11 * 8;
            pcVar4 = (char *)getLocalizedString(*(short *)(iVar13 + 4) * 0x29 +
                                                *(int *)(iVar17 + DAT_0003f2ec));
            sVar11 = *(short *)(iVar13 + 6);
            param1 = (char *)(DAT_0003f2f4 + 0x3f17a);
            goto LAB_0003f178;
          }
        }
        pcVar4 = __dest;
      }
      GL_DrawString(pcVar4,param_2 + 0x2d,local_68,0);
      local_68 = local_68 + 0x14;
      local_48 = local_48 + 1;
    }
  }
LAB_0003f23a:
  setItemInfoTotalLine(local_58);
  if ((local_3c < local_58) && ((**(uint **)(iVar17 + DAT_0003f30c) & 6) == 0)) {
    iVar3 = getDrawItemInfoStartY2();
    if (iVar3 < 0x3e) {
      GRP_SetScale(0xfffffffb);
      GRP_DrawSubImageEX(param_2 + 0x6e,param_3 + 0x3b,0x2e,0x23,*(undefined4 *)(iVar12 + 0x68),0,0,
                         1,7,1);
    }
    if ((local_3c - local_58) * 0x14 + 0x3e < iVar3) {
      GRP_SetScale(0xfffffffb);
      GRP_DrawSubImageEX(param_2 + 0x6e,param_3 + 0x36 + local_38 + -0x82,0x2e,0x23,
                         *(undefined4 *)(iVar12 + 0x6c),0,0,7,7,1);
    }
  }
  GL_SetClip(0,0,**(undefined4 **)(iVar17 + DAT_0003f310),**(undefined4 **)(iVar17 + DAT_0003f314));
  return;
}

