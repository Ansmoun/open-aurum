// cashShopTouch @ 0004f284

void cashShopTouch(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int local_1c;
  
  puVar1 = (undefined4 *)getTouchEvent();
  piVar2 = (int *)getBoxUIInfo();
  piVar3 = (int *)getButtonUIInfo();
  iVar4 = getSelectIndex();
  iVar5 = readyTouchPress();
  if (iVar5 == 0) {
    local_1c = __divsi3(iVar4,6);
    local_1c = local_1c * 6;
    uVar6 = 0;
    do {
      if (0x15 < local_1c) break;
      iVar5 = closePointToRect(*puVar1,puVar1[1],
                               (uVar6 & 1) * (*piVar3 + (piVar3[7] >> 1)) + piVar3[3],
                               piVar3[4] + ((int)(uVar6 << 0x18) >> 0x19) * piVar3[8],*piVar3,
                               piVar3[1]);
      if (iVar5 != 0) {
        setSelectIndex(local_1c);
        setPopupInfo(0,0xffffffff,*(undefined4 *)(DAT_0004f3e4 + 0x4f30c),DAT_0004f3e8,0xffffffff,
                     0x18);
        return;
      }
      local_1c = local_1c + 1;
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 != 6);
    iVar5 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + 0x19,piVar2[3] + piVar2[1] + -0x20,0x28,
                             0x1e);
    if (iVar5 == 0) {
      iVar5 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + *piVar2 + -0x41,
                               piVar2[1] + piVar2[3] + -0x20,0x28,0x1e);
      if (iVar5 == 0) {
        iVar4 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0004f3ec + 0x4f39e) + -0x1f,0,0x1f
                                 ,0x1f);
        if (iVar4 != 0) {
          setGamePlayStatus(2);
          setGameStatusGamePlaying(1);
          return;
        }
        iVar4 = closePointToRect(*puVar1,puVar1[1],(*piVar2 >> 1) + piVar2[2] + -0x14,0,200,0x28);
        if (iVar4 == 0) {
          return;
        }
        changeInGameMenu(0x22,1);
        return;
      }
      uVar6 = iVar4 + 6;
      uVar6 = uVar6 & -((uint)(uVar6 < 0x16) - ((int)uVar6 >> 0x1f));
    }
    else {
      uVar6 = iVar4 - 6;
      if ((int)uVar6 < 0) {
        uVar6 = 0x15;
      }
    }
    setSelectIndex(uVar6);
  }
  return;
}

