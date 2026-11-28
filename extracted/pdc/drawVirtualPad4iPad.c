// drawVirtualPad4iPad @ 0005fc64

void drawVirtualPad4iPad(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = DAT_0005fdf0 + 0x5fc70;
  piVar5 = *(int **)(iVar7 + DAT_0005fdf4);
  iVar2 = *piVar5;
  iVar3 = piVar5[1];
  GRP_SetScale(piVar5[2]);
  iVar6 = *(int *)(iVar7 + DAT_0005fdf8);
  GRP_DrawImageEX(*(undefined4 *)(iVar6 + 0x11c),iVar2,iVar3,4,0,1);
  pcVar4 = *(char **)(iVar7 + DAT_0005fdfc);
  if ((*pcVar4 != '\0') && (**(char **)(iVar7 + DAT_0005fe00) == '\x04')) {
    GRP_SetScale(piVar5[2]);
    GRP_DrawImageEX(*(undefined4 *)(iVar6 + 0x120),iVar2,iVar3,7,0,1);
  }
  if (*pcVar4 != '\0') {
    if (**(char **)(iVar7 + DAT_0005fe00) == '\0') {
      GL_SetFlipType(4);
      GRP_SetScale(piVar5[2]);
      GRP_DrawImageEX(*(undefined4 *)(iVar6 + 0x120),iVar2,iVar3,1,0,1);
    }
  }
  if ((*pcVar4 != '\0') && (**(char **)(iVar7 + DAT_0005fe00) == '\x02')) {
    GRP_SetScale(piVar5[2]);
    GL_SetFlipType(5);
    GRP_DrawImageEX(*(undefined4 *)(iVar6 + 0x120),iVar2 + 0x19,iVar3 + -10,5,0,1);
  }
  if ((*pcVar4 != '\0') && (**(char **)(iVar7 + DAT_0005fe00) == '\x06')) {
    GRP_SetScale(piVar5[2]);
    GL_SetFlipType(3);
    GRP_DrawImageEX(*(undefined4 *)(iVar6 + 0x120),iVar2,iVar3 + -0xc,3,0,1);
  }
  iVar2 = piVar5[4];
  iVar3 = piVar5[3];
  GRP_SetScale(piVar5[5]);
  pcVar4 = *(char **)(iVar7 + DAT_0005fe04);
  if (*pcVar4 == '\0') {
    uVar1 = *(undefined4 *)(iVar6 + 0x78);
  }
  else {
    uVar1 = *(undefined4 *)(iVar6 + 0x7c);
  }
  GRP_DrawImageEX(uVar1,iVar3,iVar2,4,0,1);
  *pcVar4 = '\0';
  iVar2 = canISave();
  if (iVar2 != 0) {
    piVar5 = *(int **)(iVar7 + DAT_0005fe08);
    iVar2 = *piVar5;
    GRP_SetAlpha(0xaa);
    GRP_DrawImage(*(undefined4 *)(iVar6 + 0x48),iVar2 + -0x7e,0,0,0);
    iVar2 = *piVar5;
    GRP_SetAlpha(0xff);
    GRP_DrawImage(*(undefined4 *)(iVar6 + 0x110),iVar2 + -200,0,0,0);
  }
  return;
}

