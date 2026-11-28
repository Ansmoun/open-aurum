// GL_DrawSubImageEX @ 0007dd00

void GL_DrawSubImageEX(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                      undefined4 *param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                      undefined4 param_9,char param_10)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  int iVar10;
  int local_20;
  undefined4 local_1c [2];
  
  local_20 = param_2;
  local_1c[0] = param_1;
  uVar1 = GL_GetScale();
  uVar2 = __floatsisf(param_3);
  uVar3 = __floatsisf(param_4);
  __mulsf3(uVar3,uVar1);
  iVar4 = __fixsfsi();
  __mulsf3(uVar2,uVar1);
  uVar5 = __fixsfsi();
  iVar10 = DAT_0007de28;
  GRP_SetAlign(local_1c,&local_20,uVar5,iVar4,param_8);
  iVar10 = iVar10 + 0x7dd5a;
  local_20 = (**(int **)(iVar10 + DAT_0007de2c) - iVar4) - local_20;
  glPushMatrix();
  glEnable(DAT_0007de30);
  glEnable(DAT_0007de34);
  glBindTexture(DAT_0007de30,*param_5);
  puVar9 = *(undefined4 **)(iVar10 + DAT_0007de38);
  iVar4 = __aeabi_fcmpge(*puVar9,0x3f800000);
  if (iVar4 == 0) {
    uVar6 = 1;
    uVar5 = DAT_0007de3c;
    if (param_10 != '\0') goto LAB_0007dda0;
  }
  else {
    uVar5 = 1;
  }
  uVar6 = DAT_0007de40;
LAB_0007dda0:
  glBlendFunc(uVar5,uVar6);
  uVar5 = __floatsisf(local_1c[0]);
  uVar6 = __floatsisf(local_20);
  uVar7 = __floatsisf(param_6);
  uVar8 = __floatsisf(param_7);
  GL_DrawTextureEX(uVar5,uVar6,uVar2,uVar3,param_5,uVar7,uVar8,uVar1,param_9);
  glDisable(DAT_0007de34);
  glDisable(DAT_0007de30);
  glPopMatrix();
  glColor4f(**(undefined4 **)(iVar10 + DAT_0007de44),**(undefined4 **)(iVar10 + DAT_0007de48),
            **(undefined4 **)(iVar10 + DAT_0007de4c),*puVar9);
  GL_SetAlpha(0xff);
  GL_SetRotate(0);
  GL_SetScale(0x3f800000);
  GL_SetFlipType(0);
  glBlendFunc(DAT_0007de3c,DAT_0007de40);
  return;
}

