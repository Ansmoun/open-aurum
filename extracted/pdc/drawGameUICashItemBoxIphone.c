// drawGameUICashItemBoxIphone @ 0004ee78

void drawGameUICashItemBoxIphone(int param_1,int param_2,int param_3,int param_4,uint param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *__s;
  int iVar6;
  
  iVar6 = DAT_0004f024 + 0x4ee88;
  if (param_5 < 0x16) {
    iVar3 = *(int *)(iVar6 + DAT_0004f028);
    iVar2 = (int)*(short *)(param_5 * 8 + iVar3);
    drawGameUIBox(param_1,param_2,param_3,param_4,0,0xb);
    GRP_SetColor(DAT_0004f02c);
    GRP_FillBox(param_1 + 3,param_2 + 3,0x12,0x12,0,2);
    iVar4 = iVar2 * 9 + *(int *)(iVar6 + DAT_0004f034);
    GRP_DrawSubImage(param_1 + 0xc,param_2 + 0xc,0x12,0x12,
                     *(undefined4 *)(*(char *)(iVar4 + 8) * 4 + *(int *)(iVar6 + DAT_0004f030)),
                     *(char *)(iVar4 + 3) * 0x12,0,4,0);
    iVar4 = (int)*(short *)(iVar3 + param_5 * 8 + 2);
    iVar5 = *(int *)(iVar6 + DAT_0004f038);
    __s = *(char **)(iVar6 + DAT_0004f03c);
    if (1 < iVar4) {
      GRP_DrawSubImage(param_1 + 0x18,param_2 + 0xe,5,6,*(undefined4 *)(iVar5 + 0xf8),0x22,0x1c,3,0)
      ;
      GRP_SetColor(DAT_0004f040);
      sprintf(__s,(char *)(DAT_0004f044 + 0x4ef60),iVar4);
      GL_DrawString(__s,param_1 + 0x1d,param_2 + 0xd,3);
    }
    uVar1 = DAT_0004f040;
    GRP_SetColor(DAT_0004f040);
    drawSimpleText(iVar2 * 0x2d + *(int *)(iVar6 + DAT_0004f048),param_1 + (param_3 >> 1) + 0x19,
                   param_2 + 4,0xa0,2,1,uVar1);
    GRP_SetColor(DAT_0004f04c);
    param_2 = param_2 + param_4;
    GRP_FillBox(param_1 + 3,param_2 + -0x13,param_3 + -6,0x10,0,2);
    GRP_SetColor(DAT_0004f02c);
    GL_DrawString(DAT_0004f050 + 0x4efda,param_1 + 10,param_2 + -0x15,0);
    GRP_SetColor(DAT_0004f054);
    sprintf(__s,(char *)(DAT_0004f058 + 0x4eff4),(int)*(short *)(iVar3 + param_5 * 8 + 4));
    GL_DrawString(__s,param_1 + param_3 + -0x26,param_2 + -0x15,2);
    GRP_DrawImage(*(undefined4 *)(iVar5 + 0x114),param_1 + param_3 + -10,param_2 + -0x16,2,0);
  }
  return;
}

