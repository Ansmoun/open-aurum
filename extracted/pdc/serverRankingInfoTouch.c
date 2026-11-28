// serverRankingInfoTouch @ 0002e670

undefined8 serverRankingInfoTouch(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 local_18;
  undefined4 local_14;
  
  puVar1 = (undefined4 *)getTouchEvent();
  piVar2 = (int *)getBoxUIInfo();
  iVar3 = readyTouchPress();
  local_18 = param_1;
  local_14 = param_2;
  if (iVar3 == 0) {
    local_18 = 0x14;
    local_14 = 0x14;
    iVar3 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + 0x23,piVar2[3] + 7);
    if (iVar3 == 0) {
      local_18 = 0x14;
      local_14 = 0x14;
      iVar3 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + *piVar2 + -0x37,piVar2[3] + 7);
      iVar4 = 4;
      if (iVar3 == 0) {
        local_18 = 0x1f;
        local_14 = 0x1f;
        iVar3 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0002e6e8 + 0x2e6ce) + -0x1f);
        if (iVar3 == 0) goto LAB_0002e6e6;
        iVar4 = 0x10;
      }
    }
    else {
      iVar4 = 3;
    }
    pressTouchKeyEvent(-iVar4);
  }
LAB_0002e6e6:
  return CONCAT44(local_14,local_18);
}

