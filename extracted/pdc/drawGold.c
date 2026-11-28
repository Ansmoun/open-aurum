// drawGold @ 00040ed8

void drawGold(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  char *__s;
  
  GRP_SetColor(DAT_00040f40);
  GRP_FillBox(param_1 + -100,param_2 + -1,0x66,0xe,0,2);
  iVar1 = DAT_00040f48;
  GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_00040f44 + 0x40f0a) + 0xac),param_1 + -0x60,
                param_2 + -1,0,0);
  GRP_SetColor(DAT_00040f4c);
  __s = *(char **)(iVar1 + 0x40f1e);
  sprintf(__s,(char *)(DAT_00040f50 + 0x40f2e),param_3);
  GL_DrawString(__s,param_1,param_2 + -2,2);
  return;
}

