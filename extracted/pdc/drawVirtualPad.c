// drawVirtualPad @ 0005f768

void drawVirtualPad(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  
  iVar4 = DAT_0005f8d4 + 0x5f774;
  piVar5 = *(int **)(iVar4 + DAT_0005f8d8);
  iVar1 = *piVar5;
  iVar2 = iVar1 + -0x50;
  iVar7 = *(int *)(iVar4 + DAT_0005f8dc);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x11c),0x50,iVar2,4,1);
  pcVar3 = *(char **)(iVar4 + DAT_0005f8e0);
  if ((*pcVar3 != '\0') && (**(char **)(iVar4 + DAT_0005f8e4) == '\x04')) {
    GRP_DrawImage(*(undefined4 *)(iVar7 + 0x120),0x50,iVar2,7,1);
  }
  if (*pcVar3 != '\0') {
    if (**(char **)(iVar4 + DAT_0005f8e4) == '\0') {
      GL_SetFlipType(4);
      GRP_DrawImageEX(*(undefined4 *)(iVar7 + 0x120),0x50,iVar2,1,0,1);
    }
  }
  if ((*pcVar3 != '\0') && (**(char **)(iVar4 + DAT_0005f8e4) == '\x02')) {
    GL_SetFlipType(5);
    GRP_DrawImageEX(*(undefined4 *)(iVar7 + 0x120),0x69,iVar1 + -0x5a,5,0,1);
  }
  if ((*pcVar3 != '\0') && (**(char **)(iVar4 + DAT_0005f8e4) == '\x06')) {
    GL_SetFlipType(3);
    GRP_DrawImageEX(*(undefined4 *)(iVar7 + 0x120),0x50,iVar1 + -0x5c,3,0,1);
  }
  piVar6 = *(int **)(iVar4 + DAT_0005f8e8);
  iVar1 = *piVar6;
  iVar2 = *piVar5 + -0x29;
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x78),iVar1 + -0x29,iVar2,4,1);
  if ('\0' < **(char **)(iVar4 + DAT_0005f8ec)) {
    GRP_DrawImage(*(undefined4 *)(iVar7 + 0x7c),iVar1 + -0x29,iVar2,4,1);
  }
  iVar1 = canISave();
  if (iVar1 != 0) {
    iVar1 = *piVar6;
    GRP_SetAlpha(0xaa);
    GRP_DrawImage(*(undefined4 *)(iVar7 + 0x48),iVar1 + -0x7e,0,0,0);
    iVar1 = *piVar6;
    GRP_SetAlpha(0xff);
    GRP_DrawImage(*(undefined4 *)(iVar7 + 0x110),iVar1 + -200,0,0,0);
  }
  return;
}

