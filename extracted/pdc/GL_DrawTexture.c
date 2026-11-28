// GL_DrawTexture @ 0007d178

void GL_DrawTexture(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                   int param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  uVar1 = __floatunsisf(*(undefined4 *)(param_5 + 4));
  uVar2 = __divsf3(param_6,uVar1);
  uVar3 = __addsf3(param_6,param_3);
  uVar4 = __divsf3(uVar3,uVar1);
  uVar1 = __floatunsisf(*(undefined4 *)(param_5 + 8));
  uVar5 = __divsf3(param_7,uVar1);
  uVar3 = __addsf3(param_7,param_4);
  uVar6 = __divsf3(uVar3,uVar1);
  uVar1 = __mulsf3(param_3,param_8);
  iVar7 = __mulsf3(uVar1,0x3f000000);
  uVar1 = __mulsf3(param_4,param_8);
  iVar8 = __mulsf3(uVar1,0x3f000000);
  uVar3 = DAT_0007d280;
  uVar1 = DAT_0007d27c;
  local_38 = iVar7 + -0x80000000;
  local_34 = iVar8 + -0x80000000;
  local_58 = uVar2;
  local_54 = uVar6;
  local_50 = uVar4;
  local_4c = uVar6;
  local_48 = uVar2;
  local_44 = uVar5;
  local_40 = uVar4;
  local_3c = uVar5;
  local_30 = iVar7;
  local_2c = local_34;
  local_28 = local_38;
  local_24 = iVar8;
  local_20 = iVar7;
  local_1c = iVar8;
  glEnableClientState(DAT_0007d27c);
  glEnableClientState(DAT_0007d284);
  glVertexPointer(2,uVar3,0,&local_38);
  glTexCoordPointer(2,uVar3,0,&local_58);
  uVar3 = __addsf3(param_1,iVar7);
  uVar2 = __addsf3(param_2,iVar8);
  glTranslatef(uVar3,uVar2,0);
  glDrawArrays(5,0,4);
  glDisableClientState(uVar1);
  glDisableClientState(DAT_0007d284);
  return;
}

