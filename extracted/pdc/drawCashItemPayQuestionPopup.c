// drawCashItemPayQuestionPopup @ 0002ff3c

void drawCashItemPayQuestionPopup(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  char *__s;
  undefined4 uVar15;
  char acStack_11c [256];
  int local_1c;
  
  iVar9 = DAT_00030244 + 0x2ff48;
  piVar5 = *(int **)(iVar9 + DAT_00030248);
  local_1c = *piVar5;
  puVar1 = (undefined4 *)getPopupArea();
  iVar2 = getSelectIndex();
  iVar3 = getCashItemListTempStruct();
  iVar6 = *(int *)(iVar2 * 4 + iVar3);
  memset(acStack_11c,0,0x20);
  drawGameUIBox(puVar1[2],puVar1[3],puVar1[4],puVar1[5],0,1);
  iVar10 = puVar1[2];
  iVar11 = puVar1[3];
  iVar12 = puVar1[4];
  iVar13 = puVar1[5];
  GRP_SetColor(DAT_0003024c);
  GRP_FillBox(iVar10 + 10,iVar11 + 10,0x12,0x12,0,2);
  iVar3 = *(int *)(iVar9 + DAT_00030254) + iVar6 * 9;
  GRP_DrawSubImage(iVar10 + 0x13,iVar11 + 0x13,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar3 + 8) * 4 + *(int *)(iVar9 + DAT_00030250)),
                   *(char *)(iVar3 + 3) * 0x12,0,4,0);
  iVar3 = getCashItemListTempStruct();
  iVar14 = (iVar2 + 0x1e) * 4;
  if (1 < *(int *)(iVar14 + iVar3)) {
    iVar3 = getCashItemListTempStruct();
    drawImageNumber(*(undefined4 *)(iVar14 + iVar3),iVar10 + 0x1a,iVar11 + 0x15,2,0,0,0,0);
  }
  GRP_SetColor(DAT_00030258);
  iVar3 = getCashItemListTempStruct();
  GL_DrawString(iVar3 + (iVar2 + 0xf) * 0x20,iVar10 + 0x26,iVar11 + 0x13,3);
  iVar3 = getNetworkStruct();
  if (*(char *)(iVar3 + 2) == '\x03') {
    uVar4 = 0xd;
    uVar7 = *(undefined4 *)(*(int *)(iVar9 + DAT_0003025c) + 0xf8);
    uVar15 = 0xf;
    uVar8 = 0xd;
  }
  else {
    if (*(char *)(iVar3 + 2) != '\x05') goto LAB_0003009c;
    uVar4 = 0x10;
    uVar7 = *(undefined4 *)(*(int *)(iVar9 + DAT_0003025c) + 0xf8);
    uVar15 = 0;
    uVar8 = 0xf;
  }
  GRP_DrawSubImage(iVar10 + iVar12 + -0x32,iVar11 + 0x24,uVar4,uVar8,uVar7,0x29,uVar15,4,1);
LAB_0003009c:
  GRP_SetColor(DAT_00030260);
  iVar3 = getCashItemListTempStruct();
  __s = *(char **)(iVar9 + DAT_00030264);
  sprintf(__s,(char *)(DAT_00030268 + 0x300b2),*(undefined4 *)((iVar2 + 0x3c) * 4 + iVar3));
  GL_DrawString(__s,iVar10 + iVar12 + -0x1e,iVar11 + 0x24,4);
  iVar2 = checkPackageItem(iVar6);
  if (iVar2 == 0) {
    iVar2 = 0;
    if (DAT_0003038c < iVar6) {
      iVar2 = iVar6 + DAT_00030390;
    }
    __s = (char *)(iVar2 * 0x99 + *(int *)(iVar9 + DAT_00030394));
    uVar4 = DAT_00030398;
  }
  else {
    iVar2 = getPackageItemIndex(iVar6);
    iVar3 = getPackageItemTempStruct();
    iVar6 = *(int *)(iVar3 + (iVar2 + 4) * 4 + 4);
    iVar3 = getPackageItemTempStruct();
    if (-1 < iVar6) {
      sprintf(__s,(char *)(DAT_0003026c + 0x30112),iVar6 * 0x2d + *(int *)(iVar9 + DAT_00030270),
              *(undefined4 *)((iVar2 + 10) * 4 + iVar3));
    }
    iVar3 = getPackageItemTempStruct();
    iVar6 = *(int *)(iVar3 + (iVar2 + 0xe) * 4 + 4);
    iVar3 = getPackageItemTempStruct();
    if (-1 < iVar6) {
      sprintf(acStack_11c,(char *)(DAT_00030274 + 0x3014a),
              iVar6 * 0x2d + *(int *)(iVar9 + DAT_00030270),
              *(undefined4 *)((iVar2 + 0x14) * 4 + iVar3));
      strcat(__s,acStack_11c);
    }
    iVar3 = getPackageItemTempStruct();
    iVar6 = *(int *)(iVar3 + (iVar2 + 0x18) * 4 + 4);
    iVar3 = getPackageItemTempStruct();
    if (-1 < iVar6) {
      sprintf(acStack_11c,(char *)(DAT_00030278 + 0x3018a),
              iVar6 * 0x2d + *(int *)(iVar9 + DAT_00030270),
              *(undefined4 *)((iVar2 + 0x1e) * 4 + iVar3));
      strcat(__s,acStack_11c);
    }
    iVar3 = getPackageItemTempStruct();
    iVar6 = *(int *)(iVar3 + (iVar2 + 0x22) * 4 + 4);
    iVar3 = getPackageItemTempStruct();
    if (-1 < iVar6) {
      sprintf(acStack_11c,(char *)(DAT_0003027c + 0x301ca),
              iVar6 * 0x2d + *(int *)(iVar9 + DAT_00030270),
              *(undefined4 *)((iVar2 + 0x28) * 4 + iVar3));
      strcat(__s,acStack_11c);
    }
    iVar3 = getPackageItemTempStruct();
    iVar6 = *(int *)(iVar3 + (iVar2 + 0x2c) * 4 + 4);
    iVar3 = getPackageItemTempStruct();
    if (-1 < iVar6) {
      sprintf(acStack_11c,(char *)(DAT_00030280 + 0x3020a),
              iVar6 * 0x2d + *(int *)(iVar9 + DAT_00030270),
              *(undefined4 *)((iVar2 + 0x32) * 4 + iVar3));
      strcat(__s,acStack_11c);
    }
    strcpy(acStack_11c,(char *)(DAT_00030284 + 0x3021e));
    strcat(__s,acStack_11c);
    uVar4 = DAT_00030288;
  }
  drawSimpleText(__s,iVar10 + 0xd,iVar11 + 0x32,iVar12 + -0x28,3,0,uVar4);
  GRP_SetColor(DAT_0003039c);
  GL_DrawString(DAT_000303a0 + 0x302d2,*puVar1,iVar11 + iVar13 + -0x3f,1);
  drawGameUIWidthBox(puVar1[8],puVar1[9],puVar1[0xc],0,0x10);
  drawGameUIWidthBox(puVar1[10],puVar1[0xb],puVar1[0xc],0,0x10);
  drawImageAlphabet(DAT_000303a4 + 0x30310,((int)puVar1[0xc] >> 1) + puVar1[8],
                    ((int)puVar1[0xd] >> 1) + puVar1[9],4,0,1,0,0);
  drawImageAlphabet(DAT_000303a8 + 0x30330,((int)puVar1[0xc] >> 1) + puVar1[10],
                    ((int)puVar1[0xd] >> 1) + puVar1[0xb],4,0,1,0,0);
  if (**(char **)(iVar9 + DAT_000303ac) == '\0') {
    iVar2 = puVar1[8];
    iVar3 = puVar1[9];
  }
  else {
    iVar2 = puVar1[10];
    iVar3 = puVar1[0xb];
  }
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar9 + DAT_000303b0) + 0x18),iVar2 + puVar1[0xc] + -0x14,
                iVar3 + puVar1[0xd] + -10,0,0);
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

