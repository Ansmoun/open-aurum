// drawObjectShadow @ 00055f10

void drawObjectShadow(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (param_1 != 0) {
    uVar1 = MC_grpGetImageProperty(param_1,0);
    uVar2 = MC_grpGetImageProperty(param_1,1);
    GRP_SetColor(0);
    GRP_SetAlpha(0x7d);
    GL_DrawShadowImage(param_2,param_3,uVar1,uVar2,param_1,0,1,0);
  }
  return;
}

