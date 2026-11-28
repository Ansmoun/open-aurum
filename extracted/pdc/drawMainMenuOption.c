// drawMainMenuOption @ 0003d8bc

undefined8 drawMainMenuOption(undefined4 param_1,undefined4 param_2)

{
  char *pcVar1;
  
  drawGameUIWidthBox(0,0x14,0x96,0);
  GRP_SetColor(DAT_0003d930);
  GL_SetFontType(3);
  GL_DrawString(DAT_0003d934 + 0x3d8e6,0x4b,0x1e,4);
  GL_SetFontType(2);
  drawCancelButton();
  if (**(char **)(DAT_0003d938 + 0x3d8f8) == '\x01') {
    pcVar1 = *(char **)(DAT_0003d940 + 0x3d90c);
    drawOptionData(**(int **)(DAT_0003d93c + 0x3d908) + -0x8c,
                   **(int **)(DAT_0003d944 + 0x3d918) + -0x54,(int)*pcVar1);
    optionDataTouch(pcVar1);
    optionDataKey(pcVar1);
  }
  return CONCAT44(param_2,0x11);
}

