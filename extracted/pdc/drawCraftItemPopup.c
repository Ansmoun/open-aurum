// drawCraftItemPopup @ 0003f864

void drawCraftItemPopup(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  short sVar5;
  char *pcVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  int *piVar10;
  char *__dest;
  int iVar11;
  char cVar12;
  int local_2c;
  
  iVar2 = getPopupArea();
  iVar11 = DAT_0003fa4c;
  cVar12 = '\0';
  drawGameUIBox(*(undefined4 *)(iVar2 + 8),*(undefined4 *)(iVar2 + 0xc),0xf0,0xb4,0,1);
  iVar11 = iVar11 + 0x3f88a;
  piVar8 = *(int **)(iVar11 + DAT_0003fa50);
  drawGameUIWidthBox(*piVar8 + -0x4b,*(int *)(iVar2 + 0xc) + 0x96,0x3e,0,0x10);
  drawGameUIWidthBox(*piVar8 + 0xe,*(int *)(iVar2 + 0xc) + 0x96,0x3e,0,0x10);
  drawImageAlphabet(DAT_0003fa54 + 0x3f8c0,*piVar8 + -0x2c,*(int *)(iVar2 + 0xc) + 0x9b,1,0,1,0,0);
  drawImageAlphabet(DAT_0003fa58 + 0x3f8da,*piVar8 + 0x2d,*(int *)(iVar2 + 0xc) + 0x9b,1,0,1,0,0);
  iVar2 = *(int *)(iVar11 + DAT_0003fa5c);
  pcVar6 = *(char **)(iVar11 + DAT_0003fa60);
  piVar10 = *(int **)(iVar11 + DAT_0003fa64);
  drawItemSimpleInfoUsingItemIdForCraft
            ((int)*(short *)(*pcVar6 * 0xe + iVar2),*piVar8 + -0x5f,*piVar10 + -0x46);
  iVar9 = *piVar8;
  local_2c = *piVar10;
  __dest = *(char **)(iVar11 + DAT_0003fa6c);
  if (*(char *)(*(int *)(iVar11 + DAT_0003fa68) + (int)*pcVar6) == '\0') {
    GRP_SetColor(0xff0000);
    sprintf(__dest,(char *)(DAT_0003fa94 + 0x3fa2c),*pcVar6 * 0x31 + *(int *)(iVar11 + DAT_0003fa98)
           );
    GL_DrawString(__dest,iVar9,local_2c + 0x1c,4);
  }
  else {
    local_2c = local_2c + -0x20;
    do {
      if (cVar12 == '\0') {
        iVar7 = iVar2 + *pcVar6 * 0xe;
        sVar1 = *(short *)(iVar7 + 2);
        sVar5 = *(short *)(iVar7 + 4);
      }
      else {
        iVar7 = iVar2 + *pcVar6 * 0xe;
        if (cVar12 == '\x01') {
          sVar1 = *(short *)(iVar7 + 6);
          sVar5 = *(short *)(iVar7 + 8);
        }
        else {
          sVar1 = *(short *)(iVar7 + 10);
          sVar5 = *(short *)(iVar7 + 0xc);
        }
      }
      iVar7 = (int)sVar1;
      strcpy(__dest,(char *)(iVar7 * 0x2d + *(int *)(iVar11 + DAT_0003fa70)));
      if (-1 < iVar7) {
        iVar3 = getItemInvenType(iVar7);
        if (iVar3 == 1) {
          uVar4 = *(undefined4 *)(iVar11 + DAT_0003fa84);
          iVar3 = DAT_0003fa88;
LAB_0003f9a8:
          sVar1 = getItemTotalCount(uVar4,(int)**(char **)(iVar11 + iVar3),iVar7);
        }
        else {
          if (iVar3 == 2) {
            uVar4 = *(undefined4 *)(iVar11 + DAT_0003fa7c);
            iVar3 = DAT_0003fa80;
            goto LAB_0003f9a8;
          }
          if (iVar3 == 0) {
            uVar4 = *(undefined4 *)(iVar11 + DAT_0003fa74);
            iVar3 = DAT_0003fa78;
            goto LAB_0003f9a8;
          }
          sVar1 = 0;
        }
        GRP_SetColor(0xff0000);
        if ((int)sVar5 <= (int)sVar1) {
          GRP_SetColor(DAT_0003fa8c);
        }
        GL_DrawString(__dest,iVar9 + -0x4f,local_2c,0);
        sprintf(__dest,(char *)(DAT_0003fa90 + 0x3f9f0),(int)sVar1,(int)sVar5);
        GL_DrawString(__dest,iVar9 + 0x51,local_2c,2);
      }
      cVar12 = cVar12 + '\x01';
      local_2c = local_2c + 0x10;
    } while (cVar12 != '\x03');
  }
  return;
}

