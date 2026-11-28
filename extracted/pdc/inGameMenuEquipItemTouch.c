// inGameMenuEquipItemTouch @ 00046034

void inGameMenuEquipItemTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int extraout_r1;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  char *pcVar8;
  int local_20;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar6 = DAT_00046174 + 0x46044;
  iVar2 = readyTouchPress();
  iVar5 = DAT_00046178;
  if (iVar2 == 0) {
    iVar2 = 0;
    do {
      if (iVar2 != 4) {
        local_20 = 0;
        if (iVar2 - 3U < 3) {
          local_20 = (int)*(char *)(iVar2 + iVar5 + 0x46060);
        }
        __aeabi_idivmod(iVar2,3);
        iVar4 = extraout_r1 * 0x29 + local_20;
        iVar3 = __divsi3(iVar2,3);
        local_20 = iVar2;
        if (4 < iVar2) {
          local_20 = iVar2 + -1;
        }
        iVar4 = closePointToRect(*puVar1,puVar1[1],iVar4 + 0x3e,iVar3 * 0x2c + 0x3c,0x22,0x28);
        iVar3 = DAT_00046180;
        if (iVar4 != 0) {
          pcVar8 = *(char **)(iVar6 + DAT_0004617c);
          *pcVar8 = (char)local_20;
          piVar7 = *(int **)(iVar6 + iVar3);
          iVar5 = (char)local_20 * 0x6a;
          iVar2 = *(int *)(iVar6 + DAT_00046184);
          *piVar7 = iVar5 + iVar2;
          if (*(short *)(iVar5 + iVar2) < 0) {
            getItemList();
            setPopupType(0xb);
          }
          else {
            **(undefined4 **)(iVar6 + DAT_00046188) = 1;
            setButtonInfoIndex(0);
            setDrawItemInfoStartY2(0x3e);
            *piVar7 = *pcVar8 * 0x6a + iVar2;
          }
          goto LAB_00046136;
        }
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 9);
    iVar5 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar6 + DAT_0004618c) + -0x28,0,0x28,0x28)
    ;
    if (iVar5 == 0) {
      if ((**(int **)(iVar6 + DAT_00046188) == 1) &&
         (-1 < *(short *)(**(char **)(iVar6 + DAT_0004617c) * 0x6a + *(int *)(iVar6 + DAT_00046184))
         )) {
        buttonInfoWindowTouch2(**(int **)(iVar6 + DAT_00046190) + 10,0x1e);
      }
    }
    else {
      setGamePlayStatus(4);
      changeInGameMenu(0x1c,0);
LAB_00046136:
      play(0x1b,0);
    }
  }
  return;
}

