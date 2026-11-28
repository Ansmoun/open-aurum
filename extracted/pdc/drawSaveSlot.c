// drawSaveSlot @ 0004ad84

void drawSaveSlot(int param_1,int param_2,int param_3)

{
  int iVar1;
  int param6;
  int param4;
  int param5;
  int iVar2;
  char *param0;
  
  iVar2 = DAT_0004ae38;
  GRP_SetColor(DAT_0004ae3c);
  iVar2 = iVar2 + 0x4ad9c;
  param0 = *(char **)(iVar2 + DAT_0004ae40);
  iVar1 = *(int *)(iVar2 + DAT_0004ae44) + param_3 * 0x14;
  param4 = *(int *)(iVar1 + 8);
  param5 = *(int *)(iVar1 + 0xc);
  param6 = *(int *)(iVar1 + 0x10);
  sprintf(param0,(char *)(DAT_0004ae48 + 0x4adb0),
          *(int *)(param_3 * 0x14 + *(int *)(iVar2 + DAT_0004ae44)),*(int *)(iVar1 + 4),param4,
          param5,param6);
  GL_DrawString(param0,param_1,param_2,1);
  iVar1 = (int)*(short *)(*(int *)(iVar2 + DAT_0004ae4c) + param_3 * 2);
  if (-1 < iVar1) {
    GL_DrawString(iVar1 * 0x31 + *(int *)(iVar2 + DAT_0004ae50),param_1,param_2 + 0x12,1);
  }
  sprintf(param0,(char *)(DAT_0004ae58 + 0x4ae00),
          (int)*(short *)(param_3 * 2 + *(int *)(iVar2 + DAT_0004ae54)),
          *(int *)(iVar2 + DAT_0004ae54),param4,param5,param6);
  GL_DrawString(param0,param_1 + -0x2d,param_2 + 0x25,0);
  GL_DrawString(*(char *)(*(int *)(iVar2 + DAT_0004ae5c) + param_3) * 0x10 +
                *(int *)(iVar2 + DAT_0004ae60),param_1 + 10,param_2 + 0x25,0);
  return;
}

