// drawSkillSimpleInfo @ 00042da4

void drawSkillSimpleInfo(int param_1,int param_2,int param_3)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  char *__s;
  int iVar14;
  undefined4 local_34;
  char *local_1c;
  
  iVar14 = DAT_00043090 + 0x42db8;
  iVar12 = *(int *)(iVar14 + DAT_00043094);
  if (*(short *)(param_3 * 0x1a + iVar12) == 0) {
    iVar3 = getActiveSkillDetailDataIndex();
  }
  else {
    iVar3 = getPassiveSkillDetailDataIndex(param_3);
  }
  drawButtonInfoWindow2(param_1,param_2,1);
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar14 + DAT_00043098) + 0x8c),param_1 + 5,param_2 + 0x10,0
                ,0);
  iVar13 = iVar12 + param_3 * 0x1a;
  iVar8 = *(short *)(iVar13 + 2) * 0x12;
  GRP_DrawSubImage(param_1 + 8,param_2 + 0x13,0x12,0x12,
                   *(undefined4 *)
                    (*(short *)(iVar12 + param_3 * 0x1a) * 4 + *(int *)(iVar14 + DAT_0004309c)),
                   iVar8,0,0,0);
  GRP_SetColor(DAT_000430a0);
  iVar9 = *(int *)(iVar14 + DAT_000430a4);
  iVar10 = *(int *)(iVar14 + DAT_000430a8);
  __s = *(char **)(iVar14 + DAT_000430ac);
  iVar4 = iVar10 + param_3 * 0x27;
  iVar11 = *(int *)(iVar14 + DAT_000430b0);
  if (*(char *)(iVar9 + param_3) < '\x01') {
    local_34 = getLocalizedString(iVar4);
    cVar1 = *(char *)(iVar11 + param_3);
    sVar2 = *(short *)(iVar13 + 0x10);
    pcVar7 = (char *)(DAT_000430b8 + 0x42e90);
  }
  else {
    local_34 = getLocalizedString(iVar4);
    cVar1 = *(char *)(iVar11 + param_3);
    sVar2 = *(short *)(iVar13 + 0x10);
    pcVar7 = (char *)(DAT_000430b4 + 0x42e72);
    iVar8 = (int)*(char *)(iVar9 + param_3);
  }
  sprintf(__s,pcVar7,local_34,(int)cVar1,(int)sVar2,iVar8);
  drawSimpleText(__s,param_1 + 0x24,param_2 + 0x16,0xb9,5,0,DAT_000430a0);
  cVar1 = *(char *)(iVar11 + param_3);
  if (cVar1 == '\0') {
    cVar1 = '\x01';
  }
  GRP_SetColor(DAT_000430bc);
  iVar4 = (int)*(char *)(iVar9 + param_3);
  if (iVar4 < 1) {
    if (*(char *)(iVar11 + param_3) != '\0') {
      if (**(char **)(iVar14 + DAT_000430c0) != '\x02') {
        iVar8 = getLocalizedString(iVar10 + param_3 * 0x27);
        iVar4 = (int)*(char *)(iVar11 + param_3);
        pcVar7 = (char *)(DAT_000430d0 + 0x42f46);
        goto LAB_00042f44;
      }
      sprintf(__s,(char *)(DAT_000430cc + 0x42f28),(int)*(char *)(iVar11 + param_3));
      goto LAB_00042f4a;
    }
  }
  else {
    if (**(char **)(iVar14 + DAT_000430c0) == '\x02') {
      pcVar7 = (char *)(DAT_000430c4 + 0x42ee6);
      iVar8 = (int)*(char *)(iVar11 + param_3);
LAB_00042f44:
      sprintf(__s,pcVar7,iVar8,iVar4);
    }
    else {
      pcVar7 = (char *)getLocalizedString(iVar10 + param_3 * 0x27);
      sprintf(__s,(char *)(DAT_000430c8 + 0x42f02),pcVar7,(int)*(char *)(iVar11 + param_3),
              (int)*(char *)(iVar9 + param_3));
    }
LAB_00042f4a:
    GL_DrawString(__s,param_1 + 6,param_2 + 0x41,0);
  }
  iVar4 = (int)cVar1;
  if (*(short *)(iVar12 + param_3 * 0x1a) == 0) {
    GRP_SetColor(DAT_000430d4);
    iVar8 = *(int *)(iVar14 + DAT_000430d8) + iVar3 * 0xe;
    sprintf(__s,(char *)(DAT_000430dc + 0x42f8a),
            iVar4 * *(short *)(iVar8 + 2) + (int)*(short *)(iVar8 + 4));
    GL_DrawString(__s,param_1 + 0xc9,param_2 + 0x41,2);
  }
  GRP_SetColor(DAT_000430a0);
  iVar8 = *(int *)(iVar14 + DAT_000430e0);
  if (*(short *)(iVar12 + param_3 * 0x1a) == 0) {
    iVar9 = *(int *)(iVar14 + DAT_000430d8);
    if (*(short *)(iVar12 + param_3 * 0x1a + 4) == 0) {
      pcVar7 = (char *)getLocalizedString(iVar8 + param_3 * 0x6b);
      iVar9 = iVar9 + iVar3 * 0xe;
      iVar4 = iVar4 * *(short *)(iVar9 + 6) + (int)*(short *)(iVar9 + 8);
      goto LAB_00043108;
    }
    local_1c = (char *)getLocalizedString(iVar8 + param_3 * 0x6b);
    iVar9 = iVar9 + iVar3 * 0xe;
    iVar13 = __divsi3(iVar4 * *(short *)(iVar9 + 10) + (int)*(short *)(iVar9 + 0xc),0x12);
    iVar4 = iVar4 * *(short *)(iVar9 + 6) + (int)*(short *)(iVar9 + 8);
LAB_00043086:
    sprintf(__s,local_1c,iVar13,iVar4);
  }
  else {
    iVar9 = *(int *)(iVar14 + DAT_000430e4);
    if ((param_3 - 0x58U & 0xff) < 9) {
      local_1c = (char *)getLocalizedString(iVar8 + param_3 * 0x6b);
      iVar9 = iVar9 + iVar3 * 5;
      iVar13 = iVar4 * *(char *)(iVar9 + 1) + (int)*(char *)(iVar9 + 2);
      iVar4 = iVar4 * *(char *)(iVar9 + 3) + (int)*(char *)(iVar9 + 4);
      goto LAB_00043086;
    }
    pcVar7 = (char *)getLocalizedString(iVar8 + param_3 * 0x6b);
    iVar9 = iVar9 + iVar3 * 5;
    iVar4 = iVar4 * *(char *)(iVar9 + 1) + (int)*(char *)(iVar9 + 2);
LAB_00043108:
    sprintf(__s,pcVar7,iVar4);
  }
  iVar4 = param_1 + 6;
  pcVar7 = (char *)0x5;
  drawSimpleText(__s,iVar4,param_2 + 0x55,0xd7,5,0,DAT_000433c0);
  if (*(char *)(iVar11 + param_3) == '\0') {
    if (*(short *)(**(int **)(iVar14 + DAT_000433c4) + 0x90) <
        *(short *)(iVar12 + param_3 * 0x1a + 0x12)) {
      uVar5 = 0xff0000;
    }
    else {
      uVar5 = DAT_000433c0;
    }
    GRP_SetColor(uVar5);
    pcVar6 = (char *)getLocalizedString(DAT_000433c8 + 0x43164);
    sprintf(__s,(char *)(DAT_000433cc + 0x4317a),pcVar6,
            (int)*(short *)(iVar12 + param_3 * 0x1a + 0x12));
    GL_DrawString(__s,param_1 + 0x5d,param_2 + 0xaa,1);
  }
  iVar9 = iVar12 + param_3 * 0x1a;
  if ((-1 < *(short *)(iVar9 + 0x14)) &&
     ((int)*(char *)(iVar11 + *(short *)(iVar9 + 0x14)) < (int)*(short *)(iVar9 + 0x16))) {
    GRP_SetColor(0xff0000);
    pcVar6 = (char *)getLocalizedString(iVar10 + *(short *)(iVar9 + 0x14) * 0x27);
    sVar2 = *(short *)(iVar9 + 0x16);
    pcVar7 = (char *)getLocalizedString(DAT_000433d0 + 0x431d8);
    sprintf(__s,(char *)(DAT_000433d4 + 0x431e4),pcVar6,(int)sVar2,pcVar7);
    GL_DrawString(__s,param_1 + 0x5d,param_2 + 0xbe,1);
  }
  cVar1 = *(char *)(iVar11 + param_3);
  if (cVar1 < 1) {
    return;
  }
  if ((int)*(short *)(iVar12 + param_3 * 0x1a + 0x10) <= (int)cVar1) {
    return;
  }
  GRP_SetColor(DAT_000433d8);
  if (**(char **)(iVar14 + DAT_000433dc) == '\x02') {
    sprintf(__s,(char *)(DAT_000433e0 + 0x4323e),*(char *)(iVar11 + param_3) + 1,iVar11,pcVar7);
  }
  else {
    pcVar7 = (char *)getLocalizedString(iVar10 + param_3 * 0x27);
    sprintf(__s,(char *)(DAT_000433e4 + 0x4325c),pcVar7,*(char *)(iVar11 + param_3) + 1);
  }
  GL_DrawString(__s,iVar4,param_2 + 0x8c,0);
  iVar9 = (int)(char)(cVar1 + '\x01');
  if (*(short *)(iVar12 + param_3 * 0x1a) == 0) {
    GRP_SetColor(DAT_000433e8);
    iVar10 = *(int *)(iVar14 + DAT_000433ec) + iVar3 * 0xe;
    sprintf(__s,(char *)(DAT_000433f0 + 0x432a4),
            iVar9 * *(short *)(iVar10 + 2) + (int)*(short *)(iVar10 + 4));
    GL_DrawString(__s,param_1 + 0xc9,param_2 + 0x8c,2);
  }
  GRP_SetColor(DAT_000433c0);
  if (*(short *)(iVar12 + param_3 * 0x1a) == 0) {
    iVar10 = *(int *)(iVar14 + DAT_000433ec);
    if (*(short *)(iVar12 + param_3 * 0x1a + 4) != 0) {
      pcVar7 = (char *)getLocalizedString(iVar8 + param_3 * 0x6b);
      iVar10 = iVar10 + iVar3 * 0xe;
      iVar14 = __divsi3(iVar9 * *(short *)(iVar10 + 10) + (int)*(short *)(iVar10 + 0xc),0x12);
      iVar12 = iVar9 * *(short *)(iVar10 + 6) + (int)*(short *)(iVar10 + 8);
LAB_0004337c:
      sprintf(__s,pcVar7,iVar14,iVar12);
      goto LAB_000433a2;
    }
    pcVar7 = (char *)getLocalizedString(iVar8 + param_3 * 0x6b);
    iVar10 = iVar10 + iVar3 * 0xe;
    iVar14 = (int)*(short *)(iVar10 + 6);
    iVar12 = (int)*(short *)(iVar10 + 8);
  }
  else {
    iVar12 = *(int *)(iVar14 + DAT_000433f4);
    iVar8 = iVar8 + param_3 * 0x6b;
    if ((param_3 - 0x58U & 0xff) < 9) {
      pcVar7 = (char *)getLocalizedString(iVar8);
      iVar12 = iVar12 + iVar3 * 5;
      iVar14 = iVar9 * *(char *)(iVar12 + 1) + (int)*(char *)(iVar12 + 2);
      iVar12 = iVar9 * *(char *)(iVar12 + 3) + (int)*(char *)(iVar12 + 4);
      goto LAB_0004337c;
    }
    pcVar7 = (char *)getLocalizedString(iVar8);
    iVar12 = iVar12 + iVar3 * 5;
    iVar14 = (int)*(char *)(iVar12 + 1);
    iVar12 = (int)*(char *)(iVar12 + 2);
  }
  sprintf(__s,pcVar7,iVar9 * iVar14 + iVar12);
LAB_000433a2:
  drawSimpleText(__s,iVar4,param_2 + 0xa0,0xd7,5,0,DAT_000433c0);
  return;
}

