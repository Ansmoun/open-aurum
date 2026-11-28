// GL_DrawLine @ 0007cee8

void GL_DrawLine(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  iVar3 = DAT_0007cf70 + 0x7cef6;
  iVar4 = **(int **)(iVar3 + DAT_0007cf74);
  local_28 = __floatsisf();
  local_24 = __floatsisf(iVar4 - param_2);
  local_20 = __floatsisf(param_3);
  local_1c = __floatsisf(iVar4 - param_4);
  uVar1 = DAT_0007cf78;
  glEnable(DAT_0007cf78);
  uVar2 = DAT_0007cf8c;
  glColor4f(**(undefined4 **)(iVar3 + DAT_0007cf7c),**(undefined4 **)(iVar3 + DAT_0007cf80),
            **(undefined4 **)(iVar3 + DAT_0007cf84),**(undefined4 **)(iVar3 + DAT_0007cf88));
  glEnableClientState(uVar2);
  glVertexPointer(2,DAT_0007cf90,0,&local_28);
  glDrawArrays(1,0,2);
  glDisableClientState(uVar2);
  glDisable(uVar1);
  return;
}

