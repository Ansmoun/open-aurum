// GL_DrawShadowTexture @ 0007d968

void GL_DrawShadowTexture
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 *param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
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
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar1 = __floatunsisf(param_5[1]);
  uVar1 = __divsf3(param_3,uVar1);
  uVar2 = __floatunsisf(param_5[2]);
  uVar2 = __divsf3(param_4,uVar2);
  iVar3 = __mulsf3(param_3,0x3f000000);
  iVar4 = __mulsf3(param_4,0x3f000000);
  local_38 = iVar3 + -0x80000000;
  local_34 = iVar4 + -0x80000000;
  local_58 = 0;
  local_48 = 0;
  local_44 = 0;
  local_3c = 0;
  local_54 = uVar2;
  local_50 = uVar1;
  local_4c = uVar2;
  local_40 = uVar1;
  local_30 = iVar3;
  local_2c = local_34;
  local_28 = __subsf3(iVar4,iVar3);
  uVar5 = __extendsfdf2(iVar4);
  __muldf3((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),DAT_0007da68,DAT_0007da6c);
  uVar2 = __truncdfsf2();
  local_24 = uVar2;
  local_20 = __addsf3(iVar3,iVar4);
  uVar1 = DAT_0007da70;
  local_1c = uVar2;
  glBindTexture(DAT_0007da74,*param_5);
  glEnableClientState(DAT_0007da78);
  glEnableClientState(DAT_0007da7c);
  glVertexPointer(2,uVar1,0,&local_38);
  glTexCoordPointer(2,uVar1,0,&local_58);
  uVar1 = __addsf3(param_1,iVar3);
  uVar2 = __addsf3(param_2,iVar4);
  glTranslatef(uVar1,uVar2,0);
  glDrawArrays(5,0,4);
  glDisableClientState(DAT_0007da78);
  glDisableClientState(DAT_0007da7c);
  return;
}

