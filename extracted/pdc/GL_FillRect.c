// GL_FillRect @ 0007d084

void GL_FillRect(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  iVar9 = DAT_0007d154 + 0x7d090;
  iVar8 = **(int **)(iVar9 + DAT_0007d158);
  uVar1 = __floatsisf(param_3);
  uVar2 = __floatsisf(param_1);
  uVar3 = __mulsf3(uVar1,0);
  uVar3 = __addsf3(uVar3,uVar2);
  local_38 = uVar3;
  uVar4 = __floatsisf(param_4);
  uVar5 = __floatsisf((iVar8 - param_4) - param_2);
  uVar6 = __addsf3(uVar4,uVar5);
  local_34 = uVar6;
  uVar7 = __addsf3(uVar1,uVar2);
  local_30 = uVar7;
  local_2c = uVar6;
  local_28 = uVar3;
  uVar1 = __mulsf3(uVar4,0);
  local_24 = __addsf3(uVar1,uVar5);
  uVar2 = DAT_0007d160;
  uVar1 = DAT_0007d15c;
  local_20 = uVar7;
  local_1c = local_24;
  glEnable(DAT_0007d15c);
  glEnableClientState(uVar2);
  glVertexPointer(2,DAT_0007d164,0,&local_38);
  glColor4f(**(undefined4 **)(iVar9 + DAT_0007d168),**(undefined4 **)(iVar9 + DAT_0007d16c),
            **(undefined4 **)(iVar9 + DAT_0007d170),**(undefined4 **)(iVar9 + DAT_0007d174));
  glDrawArrays(5,0,4);
  glDisableClientState(uVar2);
  glDisable(uVar1);
  return;
}

