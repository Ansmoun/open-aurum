// setUnitObjPosition @ 00068d94

void setUnitObjPosition(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 uVar1;
  
  uVar1 = cOtP(param_2);
  *(undefined2 *)(param_1 + 0x92) = uVar1;
  uVar1 = cOtP(param_3);
  *(undefined2 *)(param_1 + 0x94) = uVar1;
  return;
}

