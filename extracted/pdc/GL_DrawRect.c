// GL_DrawRect @ 0007cf94

void GL_DrawRect(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  iVar7 = DAT_0007d060 + 0x7cfa0;
  iVar8 = **(int **)(iVar7 + DAT_0007d064);
  uVar1 = __floatsisf(param_3);
  uVar2 = __floatsisf(param_1);
  uVar3 = __addsf3(uVar1,uVar2);
  local_38 = uVar3;
  uVar4 = __floatsisf(param_4);
  uVar5 = __floatsisf((iVar8 - param_4) - param_2);
  uVar6 = __mulsf3(uVar4,0);
  uVar6 = __addsf3(uVar6,uVar5);
  local_34 = uVar6;
  uVar1 = __mulsf3(uVar1,0);
  local_30 = __addsf3(uVar1,uVar2);
  local_2c = uVar6;
  local_28 = local_30;
  local_24 = __addsf3(uVar4,uVar5);
  uVar1 = DAT_0007d068;
  local_20 = uVar3;
  local_1c = local_24;
  glEnable(DAT_0007d068);
  uVar2 = DAT_0007d07c;
  glColor4f(**(undefined4 **)(iVar7 + DAT_0007d06c),**(undefined4 **)(iVar7 + DAT_0007d070),
            **(undefined4 **)(iVar7 + DAT_0007d074),**(undefined4 **)(iVar7 + DAT_0007d078));
  glEnableClientState(uVar2);
  glVertexPointer(2,DAT_0007d080,0,&local_38);
  glDrawArrays(2,0,4);
  glDisableClientState(uVar2);
  glDisable(uVar1);
  return;
}

