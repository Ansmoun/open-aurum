// networkCashShopTouch @ 00030684

void networkCashShopTouch(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  uint local_28;
  int local_20;
  
  puVar1 = (undefined4 *)getTouchEvent();
  piVar2 = (int *)getBoxUIInfo();
  piVar3 = (int *)getButtonUIInfo();
  iVar4 = getSelectIndex();
  iVar5 = readyTouchPress();
  if (iVar5 == 0) {
    local_20 = __divsi3(iVar4,6);
    local_20 = local_20 * 6;
    piVar6 = *(int **)(DAT_000307b0 + 0x306c0);
    local_28 = 0;
    do {
      if (*piVar6 <= local_20) break;
      iVar5 = closePointToRect(*puVar1,puVar1[1],
                               (local_28 & 1) * (*piVar3 + (piVar3[7] >> 1)) + piVar3[3],
                               piVar3[4] + ((int)(local_28 << 0x18) >> 0x19) * piVar3[8],*piVar3,
                               piVar3[1]);
      if (iVar5 != 0) {
        setSelectIndex(local_20);
        iVar4 = 5;
        goto LAB_000307a6;
      }
      local_20 = local_20 + 1;
      local_28 = local_28 + 1 & 0xff;
    } while (local_28 != 6);
    iVar5 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + 0x23,piVar2[3] + piVar2[1] + -0x1b,0x14,
                             0x14);
    if (iVar5 == 0) {
      iVar5 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + *piVar2 + -0x37,
                               piVar2[3] + piVar2[1] + -0x1b,0x14,0x14);
      if (iVar5 == 0) {
        iVar4 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_000307b4 + 0x30794) + -0x1f,0,0x1f
                                 ,0x1f);
        if (iVar4 == 0) {
          return;
        }
        iVar4 = 0x10;
LAB_000307a6:
        pressTouchKeyEvent(-iVar4);
        return;
      }
      iVar4 = iVar4 + 6;
      if (*piVar6 <= iVar4) {
        iVar4 = 0;
      }
    }
    else {
      iVar4 = iVar4 + -6;
      if (iVar4 < 0) {
        iVar4 = *piVar6 + -1;
      }
    }
    setSelectIndex(iVar4);
  }
  return;
}

