// drawInGameMenuInventory @ 00041e00

void drawInGameMenuInventory(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  
  iVar3 = DAT_00041efc + 0x41e0c;
  piVar5 = *(int **)(iVar3 + DAT_00041f00);
  piVar7 = *(int **)(iVar3 + DAT_00041f04);
  drawGameUIBox(0,0,*piVar5,*piVar7,0,2);
  drawGameUIWidthBox(4,4,0x72,0,0x11);
  GRP_SetColor(DAT_00041f08);
  GL_SetFontType(2);
  drawThickString(DAT_00041f0c + 0x41e4a,0x39,0xe,4);
  GL_SetFontType(0);
  cVar1 = **(char **)(iVar3 + DAT_00041f10);
  if (cVar1 == '\x01') {
    iVar6 = (int)**(char **)(iVar3 + DAT_00041f1c);
    iVar8 = DAT_00041f20;
  }
  else if (cVar1 == '\x02') {
    iVar6 = (int)**(char **)(iVar3 + DAT_00041f24);
    iVar8 = DAT_00041f28;
  }
  else {
    if (cVar1 != '\0') {
      iVar6 = 0;
      iVar8 = 0;
      goto LAB_00041e98;
    }
    iVar6 = (int)**(char **)(iVar3 + DAT_00041f14);
    iVar8 = DAT_00041f18;
  }
  iVar8 = *(int *)(iVar3 + iVar8);
LAB_00041e98:
  drawMyInventoryOnMenu();
  GL_SetFontType(1);
  piVar4 = *(int **)(iVar3 + DAT_00041f2c);
  iVar2 = *piVar4;
  GRP_SetColor(DAT_00041f30);
  GRP_FillBox(iVar2 + 10,0x28,(*piVar5 >> 1) + -0x14,*piVar7 + -0x41,0,2);
  if ((**(int **)(iVar3 + DAT_00041f34) == 1) && (**(char **)(iVar3 + DAT_00041f38) < iVar6)) {
    drawItemSimpleInfo2(iVar8 + **(char **)(iVar3 + DAT_00041f38) * 0x6a,*piVar4 + 10,0x1e);
  }
  return;
}

