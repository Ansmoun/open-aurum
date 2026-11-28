// warpGateTouch @ 0004abbc

void warpGateTouch(void)

{
  char cVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  char cVar8;
  int *piVar9;
  char *pcVar10;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar7 = DAT_0004ad48 + 0x4abce;
  pcVar10 = *(char **)(iVar7 + DAT_0004ad4c);
  cVar1 = *pcVar10;
  iVar3 = readyTouchPress();
  if (iVar3 != 0) {
    return;
  }
  piVar4 = *(int **)(iVar7 + DAT_0004ad50);
  iVar5 = *piVar4;
  piVar9 = *(int **)(iVar7 + DAT_0004ad54);
  iVar3 = closePointToRect(*puVar2,puVar2[1],*piVar9 + -0x69,iVar5 + 0x6a,0x1e,0x1e);
  if (iVar3 == 0) {
    iVar3 = closePointToRect(*puVar2,puVar2[1],*piVar9 + 0x4b,iVar5 + 0x6a,0x1e,0x1e);
    if (iVar3 == 0) {
      cVar8 = '\0';
      iVar3 = 0;
      while (iVar5 = closePointToRect(*puVar2,puVar2[1],*piVar9 + -0x78,*piVar4 + -0x42 + iVar3,0xf0
                                      ,0x15), iVar5 == 0) {
        cVar8 = cVar8 + '\x01';
        iVar3 = iVar3 + 0x1f;
        if (cVar8 == '\x05') {
          iVar3 = closePointToRect(*puVar2,puVar2[1],
                                   (**(int **)(iVar7 + DAT_0004ad78) >> 1) + *piVar9 + -0x24,
                                   (*piVar4 - (**(int **)(iVar7 + DAT_0004ad7c) >> 1)) + 4,0x1f,0x1f
                                  );
          if (iVar3 == 0) {
            return;
          }
          setGamePlayStatus(2);
          play(0x1b,0);
          **(undefined1 **)(iVar7 + DAT_0004ad80) = 2;
          return;
        }
      }
      **(char **)(iVar7 + DAT_0004ad58) = cVar8;
      cVar1 = __divsi3((int)cVar1,5);
      cVar8 = cVar8 + cVar1 * '\x05';
      *pcVar10 = cVar8;
      iVar3 = (int)cVar8;
      if (iVar3 < 9) {
        if ((int)*(char *)(*(int *)(iVar7 + DAT_0004ad5c) + iVar3 * 3) ==
            (int)**(short **)(iVar7 + DAT_0004ad60)) {
          iVar3 = DAT_0004ad6c + 0x4acd2;
          uVar6 = 1;
        }
        else {
          if (*(char *)(*(int *)(iVar7 + DAT_0004ad64) + iVar3) == '\0') goto LAB_0004ace6;
          iVar3 = DAT_0004ad68 + 0x4acc4;
          uVar6 = 4;
        }
        setPopupInfo(0,0xffffffff,iVar3,DAT_0004ad70,0xffffffff,uVar6);
        **(undefined1 **)(iVar7 + DAT_0004ad74) = 0;
      }
LAB_0004ace6:
      play(0x1b,0);
      return;
    }
    if ('\x04' < *pcVar10) {
      return;
    }
    cVar1 = *pcVar10 + '\x05';
  }
  else {
    cVar1 = *pcVar10 + -5;
    if (*pcVar10 < '\x05') {
      return;
    }
  }
  *pcVar10 = cVar1;
  return;
}

