// drawInGameMenuStash @ 0004c0ec

void drawInGameMenuStash(void)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  char cVar6;
  int *piVar7;
  int local_28;
  
  iVar2 = DAT_0004c324 + 0x4c0f8;
  piVar4 = *(int **)(iVar2 + DAT_0004c328);
  piVar7 = *(int **)(iVar2 + DAT_0004c32c);
  drawGameUIBox(0,0,*piVar4,*piVar7,0,2);
  drawGameUIWidthBox(4,4,0x4a,0,0x11);
  GRP_SetColor(DAT_0004c330);
  GL_SetFontType(2);
  drawThickString(DAT_0004c334 + 0x4c138,0x29,0xe,4);
  GL_SetFontType(0);
  GRP_SetColor(DAT_0004c338);
  GRP_FillBox(0x10,0x1e,0x1e,0x1d,0,3);
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar2 + DAT_0004c33c) + 0x88),0x1f,0x2c,4,1);
  GRP_SetColor(DAT_0004c340);
  GRP_FillBox(6,0x3b,0x46,0x10,0,1);
  GRP_SetColor(DAT_0004c344);
  GL_DrawString(DAT_0004c348 + 0x4c196,0x29,0x43,4);
  cVar6 = **(char **)(iVar2 + DAT_0004c34c);
  if (cVar6 == '\x01') {
    cVar6 = **(char **)(iVar2 + DAT_0004c358);
    iVar3 = DAT_0004c35c;
LAB_0004c1d0:
    local_28 = *(int *)(iVar2 + iVar3);
  }
  else {
    if (cVar6 == '\x02') {
      cVar6 = **(char **)(iVar2 + DAT_0004c360);
      iVar3 = DAT_0004c364;
      goto LAB_0004c1d0;
    }
    if (cVar6 == '\0') {
      cVar6 = **(char **)(iVar2 + DAT_0004c350);
      iVar3 = DAT_0004c354;
      goto LAB_0004c1d0;
    }
    cVar6 = '\0';
    local_28 = 0;
  }
  piVar5 = *(int **)(iVar2 + DAT_0004c368);
  iVar3 = *piVar5;
  GL_SetFontType(0);
  drawGameUIWidthBox(iVar3 + -0x55,6,0x50,0,0x10);
  drawGameUIWidthBox(iVar3 + 5,6,0x50,0,0x10);
  pcVar1 = *(char **)(iVar2 + DAT_0004c36c);
  if (*pcVar1 == '\0') {
    GRP_SetColor(DAT_0004c370);
    GL_DrawString(DAT_0004c374 + 0x4c228,iVar3 + -0x2d,10,1);
    GRP_SetColor(DAT_0004c378);
    GL_DrawString(DAT_0004c37c + 0x4c23a,iVar3 + 0x2d,10,1);
    drawMyStashInven(0x1e,0x5f);
  }
  else {
    GRP_SetColor(DAT_0004c378);
    GL_DrawString(DAT_0004c380 + 0x4c25e,iVar3 + -0x2d,10,1);
    GRP_SetColor(DAT_0004c370);
    GL_DrawString(DAT_0004c384 + 0x4c270,iVar3 + 0x2d,10,1);
    drawMyInventoryOnMenu();
  }
  iVar3 = *piVar5;
  GRP_SetColor(DAT_0004c388);
  GRP_FillBox(iVar3 + 10,0x28,(*piVar4 >> 1) + -0x14,*piVar7 + -0x41,0,2);
  GL_SetFontType(1);
  if (**(int **)(iVar2 + DAT_0004c38c) == 1) {
    if (*pcVar1 == '\0') {
      iVar3 = (int)**(char **)(iVar2 + DAT_0004c398);
      if ((**(char **)(iVar2 + DAT_0004c39c) <= iVar3) ||
         (**(char **)(iVar2 + DAT_0004c394) != '\x02')) goto LAB_0004c31c;
      local_28 = *(int *)(iVar2 + DAT_0004c3a0);
    }
    else {
      iVar3 = (int)**(char **)(iVar2 + DAT_0004c390);
      if ((cVar6 <= iVar3) || (**(char **)(iVar2 + DAT_0004c394) != '\x01')) goto LAB_0004c31c;
    }
    drawItemSimpleInfo2(iVar3 * 0x6a + local_28,*piVar5 + 10,0x1e);
  }
LAB_0004c31c:
  drawCancelButton();
  return;
}

