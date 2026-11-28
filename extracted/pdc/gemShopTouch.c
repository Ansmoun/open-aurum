// gemShopTouch @ 0004fe44

void gemShopTouch(void)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  char *pcVar9;
  int iVar10;
  uint local_34;
  undefined4 local_30 [4];
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_18 [4];
  
  puVar1 = (undefined4 *)getTouchEvent();
  piVar2 = (int *)getBoxUIInfo();
  piVar3 = (int *)getButtonUIInfo();
  local_30[0] = *(undefined4 *)(DAT_0004ffe0 + 0x4fe64);
  local_30[1] = *(undefined4 *)(DAT_0004ffe0 + 0x4fe68);
  local_30[2] = *(undefined4 *)(DAT_0004ffe0 + 0x4fe6c);
  local_30[3] = *(undefined4 *)(DAT_0004ffe0 + 0x4fe70);
  uStack_20 = *(undefined4 *)(DAT_0004ffe0 + 0x4fe74);
  uStack_1c = *(undefined4 *)(DAT_0004ffe0 + 0x4fe78);
  iVar10 = DAT_0004ffe4 + 0x4fe76;
  iVar4 = readyTouchPress(auStack_18,local_30[3],DAT_0004ffe0 + 0x4fe7c);
  if (iVar4 == 0) {
    local_34 = 0;
    while (iVar4 = closePointToRect(*puVar1,puVar1[1],
                                    piVar3[3] + (local_34 & 1) * ((piVar3[7] >> 1) + *piVar3),
                                    piVar3[4] + ((int)(local_34 << 0x18) >> 0x19) * piVar3[8],
                                    *piVar3,piVar3[1]), iVar4 == 0) {
      if (local_34 == 5) {
        iVar4 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar10 + DAT_0004fff8) + -0x1f,0,0x1f,
                                 0x1f);
        if (iVar4 != 0) {
          pcVar8 = *(char **)(iVar10 + DAT_0004fffc);
          pcVar9 = *(char **)(iVar10 + DAT_00050000);
          if ((*pcVar8 == -1) && (*pcVar9 == -1)) {
            setGamePlayStatus(2);
            setGameStatusGamePlaying(1);
          }
          else if (*pcVar9 == '\x02') {
            setGamePlayStatus();
            setGameStatusGamePlaying((int)*pcVar8);
            if (*pcVar8 == '\x05') {
              setUnitStatus(**(undefined4 **)(iVar10 + DAT_00050004),4);
            }
          }
          else if (*pcVar9 == '\x04') {
            setGamePlayStatus();
            changeInGameMenu((int)*pcVar8,1);
          }
          *pcVar9 = -1;
          *pcVar8 = -1;
          return;
        }
        iVar4 = closePointToRect(*puVar1,puVar1[1],(*piVar2 >> 1) + piVar2[2] + -0x14,0,200,0x28);
        if (iVar4 == 0) {
          return;
        }
        if (**(char **)(iVar10 + DAT_00050008) == '\0') {
          changeInGameMenu(0x21,1);
          return;
        }
        return;
      }
      local_34 = local_34 + 1;
    }
    setSelectIndex();
    iVar6 = **(int **)(iVar10 + DAT_0004ffe8);
    iVar4 = getSelectIndex();
    if (iVar6 + *(int *)(iVar4 * 4 + *(int *)(iVar10 + DAT_0004ffec)) < 0x3e9) {
      iVar4 = getSelectIndex();
      uVar7 = local_30[iVar4];
      uVar5 = getSelectIndex();
      requestPurchase(uVar7,uVar5);
    }
    else {
      setPopupInfo(0,0xffffffff,DAT_0004fff0 + 0x4ff02,DAT_0004fff4,0xffffffff,1);
    }
  }
  return;
}

