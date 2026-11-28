// inGameMenuSkillTreeTouch @ 00045ab0

void inGameMenuSkillTreeTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  int *piVar6;
  int iVar7;
  byte bVar8;
  int *piVar9;
  char cVar10;
  int *piVar11;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar7 = DAT_00045ce8 + 0x45ac6;
  if (iVar2 != 0) {
    return;
  }
  piVar9 = *(int **)(iVar7 + DAT_00045cec);
  piVar11 = *(int **)(iVar7 + DAT_00045cf0);
  piVar6 = *(int **)(iVar7 + DAT_00045cf4);
  iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar9 + -0x24,(*piVar11 - (*piVar6 >> 1)) + 4,0x1f,
                           0x1f);
  if (iVar2 == 0) {
    iVar2 = 0x18;
    cVar10 = '\0';
    do {
      iVar3 = closePointToRect(*puVar1,puVar1[1],iVar2,0x19,0x3c,0x1e);
      if (iVar3 != 0) {
        **(char **)(iVar7 + DAT_00045cfc) = cVar10;
        **(undefined1 **)(iVar7 + DAT_00045cf8) = 0;
        **(undefined4 **)(iVar7 + DAT_00045d00) = 1;
        setButtonInfoIndex(0);
        setDrawItemInfoStartY2(0x3e);
        goto LAB_00045b5a;
      }
      cVar10 = cVar10 + '\x01';
      iVar2 = iVar2 + 0x46;
    } while (cVar10 != '\x03');
    pcVar4 = *(char **)(iVar7 + DAT_00045cfc);
    bVar8 = 0;
    if (*pcVar4 == '\0') {
      iVar2 = 0x47;
      cVar10 = '\0';
      do {
        iVar3 = closePointToRect(*puVar1,puVar1[1],0x14,iVar2,0xdc,0x24);
        if (iVar3 != 0) {
          **(char **)(iVar7 + DAT_00045cf8) = cVar10;
          goto LAB_00045b5a;
        }
        cVar10 = cVar10 + '\x01';
        iVar2 = iVar2 + 0x25;
      } while (cVar10 != '\x06');
      iVar2 = closePointToRect(*puVar1,puVar1[1],0x136,*piVar6 + -0x41,100,0x23);
      if (iVar2 == 0) {
        return;
      }
      if (*(char *)(*(int *)(iVar7 + DAT_00045d04) + (int)**(char **)(iVar7 + DAT_00045cf8)) <
          '\x01') {
        return;
      }
      **(char **)(iVar7 + DAT_00045d08) = **(char **)(iVar7 + DAT_00045cf8);
      setPopupType(0);
    }
    else {
      do {
        uVar5 = (uint)(char)(bVar8 & 3);
        if (uVar5 < 2) {
          iVar2 = uVar5 * 0x2d + 0x24;
        }
        else {
          iVar2 = (uVar5 - 2) * 0x2d + 0x97;
        }
        iVar3 = (int)((uint)bVar8 << 0x18) >> 0x1a;
        if ((int)((uint)bVar8 << 0x18) >> 0x18 < 8) {
          iVar3 = iVar3 * 0x25 + 0x67;
        }
        else {
          iVar3 = (iVar3 + -2) * 0x25 + 0xd9;
        }
        iVar2 = closePointToRect(*puVar1,puVar1[1],iVar2 + -5,iVar3 + -5,0x25,0x25);
        if (iVar2 != 0) {
          **(byte **)(iVar7 + DAT_00045cf8) = bVar8;
          if (0x7f < **(byte **)(iVar7 + DAT_00045d0c)) {
            return;
          }
          **(undefined4 **)(iVar7 + DAT_00045d00) = 1;
          setButtonInfoIndex(0);
          setDrawItemInfoStartY2(0x3e);
          goto LAB_00045b5a;
        }
        bVar8 = bVar8 + 1;
      } while (bVar8 != 0x10);
      iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar9 + -0x24,(*piVar11 - (*piVar6 >> 1)) + 4,
                               0x1f,0x1f);
      if (iVar2 == 0) {
        if (**(int **)(iVar7 + DAT_00045d00) != 1) {
          return;
        }
        if (*pcVar4 == '\0') {
          return;
        }
        if (**(byte **)(iVar7 + DAT_00045d0c) < 0x80) {
          buttonInfoWindowTouch2(**(int **)(iVar7 + DAT_00045d10) + 10,0x1e);
          return;
        }
        return;
      }
      setGamePlayStatus(4);
      changeInGameMenu(0x1c,0);
      **(undefined1 **)(iVar7 + DAT_00045cf8) = 3;
    }
  }
  else {
    setGamePlayStatus(4);
    changeInGameMenu(0x1c,0);
    **(undefined1 **)(iVar7 + DAT_00045cf8) = 3;
  }
LAB_00045b5a:
  play(0x1b,0);
  return;
}

