// drawShop @ 00046928

void drawShop(void)

{
  char cVar1;
  undefined4 uVar2;
  char *pcVar3;
  uint uVar4;
  char *__format;
  char cVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  int *piVar13;
  int local_2c;
  int local_20;
  
  iVar10 = DAT_00046c04 + 0x46934;
  pcVar3 = *(char **)(iVar10 + DAT_00046c08);
  cVar1 = *pcVar3;
  if (cVar1 == '\x01') {
    cVar1 = **(char **)(iVar10 + DAT_00046c14);
    iVar8 = DAT_00046c18;
LAB_0004696a:
    local_20 = *(int *)(iVar10 + iVar8);
  }
  else {
    if (cVar1 == '\x02') {
      cVar1 = **(char **)(iVar10 + DAT_00046c1c);
      iVar8 = DAT_00046c20;
      goto LAB_0004696a;
    }
    if (cVar1 == '\0') {
      cVar1 = **(char **)(iVar10 + DAT_00046c0c);
      iVar8 = DAT_00046c10;
      goto LAB_0004696a;
    }
    cVar1 = '\0';
    local_20 = 0;
  }
  piVar11 = *(int **)(iVar10 + DAT_00046c24);
  piVar12 = *(int **)(iVar10 + DAT_00046c28);
  drawGameUIBox(0,0,*piVar11,*piVar12,0,2);
  drawGameUIWidthBox(4,4,0x41,0,0x11);
  GRP_SetColor(DAT_00046c2c);
  GL_SetFontType(2);
  drawThickString(DAT_00046c30 + 0x469b8,0x24,0xe,4);
  GL_SetFontType(0);
  cVar5 = *pcVar3;
  if (cVar5 == '\x01') {
    cVar1 = **(char **)(iVar10 + DAT_00046c14);
    iVar8 = DAT_00046c18;
LAB_000469fc:
    local_20 = *(int *)(iVar10 + iVar8);
  }
  else {
    if (cVar5 == '\x02') {
      cVar1 = **(char **)(iVar10 + DAT_00046c1c);
      iVar8 = DAT_00046c20;
      goto LAB_000469fc;
    }
    if (cVar5 == '\0') {
      cVar1 = **(char **)(iVar10 + DAT_00046c0c);
      iVar8 = DAT_00046c10;
      goto LAB_000469fc;
    }
  }
  piVar13 = *(int **)(iVar10 + DAT_00046c34);
  iVar8 = *piVar13;
  drawGameUIWidthBox(iVar8 + -0x55,6,0x50,0,0x10);
  drawGameUIWidthBox(iVar8 + 5,6,0x50,0,0x10);
  pcVar3 = *(char **)(iVar10 + DAT_00046c38);
  if (*pcVar3 == '\0') {
    GRP_SetColor(DAT_00046c44);
    GL_DrawString(DAT_00046c4c + 0x46a7e,iVar8 + -0x2d,10,1);
    GRP_SetColor(DAT_00046c3c);
    GL_DrawString(DAT_00046c50 + 0x46a90,iVar8 + 0x2d,10,1);
    drawMyInventoryOnMenu();
  }
  else {
    GRP_SetColor(DAT_00046c3c);
    GL_DrawString(DAT_00046c40 + 0x46a48,iVar8 + -0x2d,10,1);
    GRP_SetColor(DAT_00046c44);
    GL_DrawString(DAT_00046c48 + 0x46a5a,iVar8 + 0x2d,10,1);
    drawShopInventory(0x1e,0x5f);
  }
  iVar8 = *piVar13;
  GRP_SetColor(DAT_00046c54);
  GRP_FillBox(iVar8 + 10,0x28,(*piVar11 >> 1) + -0x14,*piVar12 + -0x41,0,2);
  GL_SetFontType(1);
  if (*pcVar3 == '\0') {
    pcVar7 = *(char **)(iVar10 + DAT_00046ec4);
    if (*pcVar7 < cVar1) {
      iVar9 = *piVar12;
      GRP_SetColor(DAT_00046ea0);
      GRP_FillBox(10,iVar9 + -0x19,0x66,0xe,0,2);
      GRP_SetColor(DAT_00046ea4);
      iVar9 = iVar9 + -0x1a;
      GL_DrawString(DAT_00046ec8 + 0x46d70,0xe,iVar9,0);
      **(int **)(iVar10 + DAT_00046ecc) = local_20 + *pcVar7 * 0x6a;
      uVar2 = getItemSellPrice();
      pcVar7 = *(char **)(iVar10 + DAT_00046eb8);
      sprintf(pcVar7,(char *)(DAT_00046ed0 + 0x46d98),uVar2);
      GRP_SetColor(DAT_00046ed4);
      iVar8 = 0x6b;
LAB_00046da8:
      GL_DrawString(pcVar7,iVar8,iVar9,2);
    }
  }
  else {
    iVar8 = *piVar13;
    iVar9 = iVar8 + -0x7d;
    GRP_SetColor(DAT_00046c58);
    if (**(char **)(iVar10 + DAT_00046c5c) == '\x03') {
      pcVar7 = *(char **)(iVar10 + DAT_00046c60);
      if (*pcVar7 < **(char **)(iVar10 + DAT_00046c64)) {
        GRP_SetColor(DAT_00046c68);
        GRP_FillBox(iVar9,0x3a,0x66,0xe,0,2);
        GRP_SetColor(DAT_00046c6c);
        GL_DrawString(DAT_00046c70 + 0x46b40,iVar8 + -0x79,0x39,0);
        iVar9 = (int)*pcVar7;
        local_2c = *(int *)(iVar10 + DAT_00046c74);
        uVar4 = (uint)*(byte *)(local_2c + iVar9 * 0x6a + 0x12);
        cVar5 = '\0';
        if (uVar4 < 5) {
          cVar5 = *(char *)(DAT_00046c78 + 0x46b74 + uVar4);
        }
        pcVar7 = *(char **)(iVar10 + DAT_00046c7c);
        __format = (char *)(DAT_00046c80 + 0x46b6e);
LAB_00046be2:
        iVar9 = *(int *)(*(short *)(local_2c + iVar9 * 0x6a) * 4 + *(int *)(iVar10 + DAT_00046c9c))
                * (int)cVar5;
LAB_00046d14:
        sprintf(pcVar7,__format,iVar9);
        GRP_SetColor(DAT_00046ec0);
        iVar8 = iVar8 + -0x1f;
        iVar9 = 0x39;
        goto LAB_00046da8;
      }
    }
    else if (**(char **)(iVar10 + DAT_00046c5c) == '\x04') {
      pcVar7 = *(char **)(iVar10 + DAT_00046c84);
      if (*pcVar7 < **(char **)(iVar10 + DAT_00046c88)) {
        GRP_SetColor(DAT_00046c68);
        GRP_FillBox(iVar9,0x3a,0x66,0xe,0,2);
        GRP_SetColor(DAT_00046c6c);
        GL_DrawString(DAT_00046c8c + 0x46bb2,iVar8 + -0x79,0x39,0);
        iVar9 = (int)*pcVar7;
        local_2c = *(int *)(iVar10 + DAT_00046c90);
        uVar4 = (uint)*(byte *)(local_2c + iVar9 * 0x6a + 0x12);
        cVar5 = '\0';
        if (uVar4 < 5) {
          cVar5 = *(char *)(DAT_00046c94 + 0x46bef + uVar4);
        }
        pcVar7 = *(char **)(iVar10 + DAT_00046c7c);
        __format = (char *)(DAT_00046c98 + 0x46be4);
        goto LAB_00046be2;
      }
    }
    else {
      pcVar6 = *(char **)(iVar10 + DAT_00046e98);
      if (*pcVar6 < **(char **)(iVar10 + DAT_00046e9c)) {
        GRP_SetColor(DAT_00046ea0);
        GRP_FillBox(iVar9,0x3a,0x66,0xe,0,2);
        GRP_SetColor(DAT_00046ea4);
        GL_DrawString(DAT_00046ea8 + 0x46ce4,iVar8 + -0x79,0x39,0);
        iVar9 = **(int **)(iVar10 + DAT_00046eac);
        __format = (char *)(DAT_00046eb4 + 0x46cfc);
        **(int **)(iVar10 + DAT_00046eb0) = iVar9;
        pcVar7 = *(char **)(iVar10 + DAT_00046eb8);
        iVar9 = *(int *)(*(short *)(*pcVar6 * 2 + iVar9) * 4 + *(int *)(iVar10 + DAT_00046ebc));
        goto LAB_00046d14;
      }
    }
  }
  if (**(int **)(iVar10 + DAT_00046ed8) != 1) goto LAB_00046e84;
  if (*pcVar3 == '\0') {
    iVar8 = (int)**(char **)(iVar10 + DAT_00046ec4);
    if ((cVar1 <= iVar8) || (**(char **)(iVar10 + DAT_00046ef8) != '\x01')) goto LAB_00046e84;
  }
  else {
    if (**(char **)(iVar10 + DAT_00046edc) == '\x03') {
      iVar8 = (int)**(char **)(iVar10 + DAT_00046ee0);
      if (**(char **)(iVar10 + DAT_00046ee4) <= iVar8) goto LAB_00046e84;
      iVar9 = DAT_00046ee8;
    }
    else {
      if (**(char **)(iVar10 + DAT_00046edc) != '\x04') {
        if (((int)**(char **)(iVar10 + DAT_00046e98) < (int)**(char **)(iVar10 + DAT_00046e9c)) &&
           (**(char **)(iVar10 + DAT_00046ef8) == '\x02')) {
          drawItemSimpleInfoUsingItemId
                    ((int)*(short *)(**(char **)(iVar10 + DAT_00046e98) * 2 +
                                    **(int **)(iVar10 + DAT_00046eb0)),*piVar13 + 10,0x1e,0);
        }
        goto LAB_00046e84;
      }
      iVar8 = (int)**(char **)(iVar10 + DAT_00046eec);
      if (**(char **)(iVar10 + DAT_00046ef0) <= iVar8) goto LAB_00046e84;
      iVar9 = DAT_00046ef4;
    }
    local_20 = *(int *)(iVar10 + iVar9);
  }
  drawItemSimpleInfo2(local_20 + iVar8 * 0x6a,*piVar13 + 10,0x1e);
LAB_00046e84:
  if (**(int **)(iVar10 + DAT_00046efc) == 0) {
    drawCancelButton();
  }
  return;
}

