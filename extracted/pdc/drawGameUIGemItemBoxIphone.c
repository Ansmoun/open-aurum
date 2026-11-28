// drawGameUIGemItemBoxIphone @ 0004fb10

/* drawGameUIGemItemBoxIphone(int, int, int, int, int) */

void drawGameUIGemItemBoxIphone(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  char *param0;
  
  if ((uint)param_5 < 6) {
    drawGameUIBox(param_1,param_2,param_3,param_4,0,0xb);
    GRP_SetColor(DAT_0004fc04);
    GRP_FillBox(param_1 + 3,param_2 + 3,0x12,0x12,0,2);
    iVar1 = DAT_0004fc0c;
    GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_0004fc08 + 0x4fb58) + 0x114),param_1 + 2,param_2 + 2,
                  0,0);
    GRP_SetColor(DAT_0004fc10);
    param0 = *(char **)(iVar1 + 0x4fb74);
    sprintf(param0,(char *)(DAT_0004fc18 + 0x4fb82),
            *(int *)(param_5 * 4 + *(int *)(DAT_0004fc14 + 0x4fb76)));
    GL_DrawString(param0,param_1 + 0x28,param_2 + 0xc,3);
    GRP_SetColor(DAT_0004fc1c);
    GRP_FillBox(param_1 + 3,param_2 + param_4 + -0x13,param_3 + -6,0x10,0,2);
    GRP_SetColor(DAT_0004fc04);
    iVar1 = param_2 + param_4 + -0xb;
    GL_DrawString(DAT_0004fc20 + 0x4fbcc,param_1 + 10,iVar1,3);
    GRP_SetColor(DAT_0004fc24);
    sprintf(param0,(char *)(DAT_0004fc28 + 0x4fbe2),param_5 * 6 + *(int *)(DAT_0004fc2c + 0x4fbe6));
    GL_DrawString(param0,param_1 + param_3 + -0x12,iVar1,5);
  }
  return;
}

