// myRankingInfoTouch @ 0002e21c

undefined8 myRankingInfoTouch(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_18;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)getTouchEvent();
  piVar2 = (int *)getBoxUIInfo();
  iVar3 = readyTouchPress();
  local_18 = param_1;
  local_14 = param_2;
  if (iVar3 == 0) {
    local_18 = 0x43;
    local_14 = 0x16;
    iVar3 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + *piVar2 + -0x4d,
                             piVar2[3] + piVar2[1] + -0x1f);
    uVar4 = 0x23;
    if (iVar3 == 0) {
      local_18 = 0x1f;
      local_14 = 0x1f;
      iVar3 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0002e280 + 0x2e264) + -0x1f);
      if (iVar3 == 0) goto LAB_0002e27c;
      uVar4 = 0xfffffff0;
    }
    pressTouchKeyEvent(uVar4);
  }
LAB_0002e27c:
  return CONCAT44(local_14,local_18);
}

