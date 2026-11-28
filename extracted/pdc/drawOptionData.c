// drawOptionData @ 0003944c

void drawOptionData(int param_1,int param_2)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_34;
  undefined4 local_20 [3];
  
  local_20[0] = DAT_00039600;
  iVar3 = DAT_00039604 + 0x3945e;
  local_20[1] = DAT_00039608;
  pcVar1 = *(char **)(iVar3 + DAT_0003960c);
  if ((*pcVar1 == '\t') && (iVar4 = isPad(), iVar4 != 0)) {
    uVar2 = 0xec;
  }
  else {
    uVar2 = 0xc4;
  }
  drawGameUIBox(param_1,param_2,0x118,uVar2,0,0);
  local_34 = 0;
  iVar4 = param_2 + 0x1b;
  do {
    GRP_SetColor(DAT_00039610);
    GL_DrawString(local_34 * 0x10 + *(int *)(iVar3 + DAT_00039614),param_1 + 0x46,iVar4,4);
    iVar5 = param_1 + 0xd7;
    drawGameUIWidthBox(iVar5,iVar4,0x46,4,0x14);
    iVar4 = iVar4 + 0x24;
    local_34 = local_34 + 1;
  } while (local_34 != 5);
  GRP_SetScale(0);
  drawImageAlphabet(local_20 + **(char **)(iVar3 + DAT_00039618),iVar5,param_2 + 0x1b,4,0,1,2,0);
  drawImageAlphabet(local_20 + **(char **)(iVar3 + DAT_0003961c),iVar5,param_2 + 0x3f,4,0,1,2,0);
  drawImageAlphabet(local_20 + **(byte **)(iVar3 + DAT_00039620),iVar5,param_2 + 99,4,0,1,2,0);
  drawImageAlphabet(local_20 + **(byte **)(iVar3 + DAT_00039624),iVar5,param_2 + 0x87,4,0,1,2,0);
  drawImageAlphabet(local_20 + **(byte **)(iVar3 + DAT_00039628),iVar5,param_2 + 0xab,4,0,1,2,0);
  if ((*pcVar1 == '\t') && (iVar3 = isPad(), iVar3 != 0)) {
    param_2 = param_2 + 0xcf;
    drawGameUIWidthBox(iVar5,param_2,100,4,0x10);
    GRP_SetColor(DAT_0003962c);
    GL_DrawString(DAT_00039630 + 0x395d0,iVar5,param_2,4);
    GRP_SetColor(DAT_00039610);
    GL_DrawString(DAT_00039634 + 0x395e2,param_1 + 0x46,param_2,4);
  }
  drawCancelButton();
  return;
}

