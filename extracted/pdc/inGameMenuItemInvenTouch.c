// inGameMenuItemInvenTouch @ 00045d14

void inGameMenuItemInvenTouch(void)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char cVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  short *psVar10;
  uint uVar11;
  int iVar12;
  int local_24;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar9 = DAT_00045fe8 + 0x45d26;
  pcVar5 = *(char **)(iVar9 + DAT_00045fec);
  cVar7 = *pcVar5;
  if (cVar7 == '\x01') {
    iVar12 = DAT_00045ff0;
LAB_00045d48:
    iVar12 = *(int *)(iVar9 + iVar12);
  }
  else {
    if (cVar7 == '\x02') {
      iVar12 = DAT_00045ff4;
      goto LAB_00045d48;
    }
    iVar12 = 0;
    if (cVar7 == '\0') {
      iVar12 = DAT_00045ff8;
      goto LAB_00045d48;
    }
  }
  iVar3 = readyTouchPress();
  if (iVar3 != 0) {
    return;
  }
  local_24 = 0x72;
  iVar3 = 0;
  do {
    iVar4 = closePointToRect(*puVar2,puVar2[1],local_24,0x1b,0x28,0x28);
    iVar8 = DAT_00045ff0;
    if (iVar4 != 0) {
      if (iVar3 == 1) {
        *pcVar5 = '\x01';
      }
      else if (iVar3 == 2) {
        *pcVar5 = '\x02';
        iVar8 = DAT_00045ff4;
      }
      else {
        *pcVar5 = '\0';
        iVar8 = DAT_00045ff8;
      }
      iVar12 = DAT_00046000;
      psVar10 = *(short **)(iVar9 + iVar8);
      pcVar5 = *(char **)(iVar9 + DAT_00045ffc);
      *pcVar5 = '\0';
      **(undefined1 **)(iVar9 + iVar12) = 0;
      if (*psVar10 < 0) {
        return;
      }
      **(undefined4 **)(iVar9 + DAT_00046004) = 1;
      setButtonInfoIndex();
      setDrawItemInfoStartY2(0x3e);
      **(undefined4 **)(iVar9 + DAT_00046008) = psVar10 + *pcVar5 * 0x35;
      return;
    }
    iVar3 = iVar3 + 1;
    local_24 = local_24 + 0x2d;
  } while (iVar3 != 3);
  iVar3 = closePointToRect(*puVar2,puVar2[1],10,0x1b,0x28,0x28);
  if (iVar3 != 0) {
    sortAllItemInven(0);
    return;
  }
  uVar11 = 0;
  do {
    iVar3 = closePointToRect(*puVar2,puVar2[1],(uVar11 & 3) * 0x32 + 0x21,
                             ((int)uVar11 >> 2) * 0x28 + 0x65,0x23,0x23);
    if (iVar3 != 0) {
      **(char **)(iVar9 + DAT_00046000) = (char)uVar11;
      iVar3 = DAT_0004600c;
      pcVar5 = *(char **)(iVar9 + DAT_00045ffc);
      cVar7 = (char)uVar11 +
              (char)((int)(((uint)((int)*pcVar5 >> 0x1f) >> 0x1c) + (int)*pcVar5) >> 4) * '\x10';
      *pcVar5 = cVar7;
      **(char **)(iVar9 + iVar3) = cVar7;
      **(char **)(iVar9 + DAT_00046010) = cVar7;
      if (**(char **)(iVar9 + DAT_00046014) != '\x01') {
        return;
      }
      if (*(short *)(cVar7 * 0x6a + iVar12) < 0) {
        return;
      }
      puVar2 = *(undefined4 **)(iVar9 + DAT_00046004);
      goto LAB_00045ede;
    }
    uVar11 = uVar11 + 1;
  } while (uVar11 != 0x10);
  iVar3 = isPad();
  if (iVar3 == 0) {
    iVar3 = 0x11a;
  }
  else {
    iVar3 = **(int **)(iVar9 + DAT_00046018) + 0x78;
  }
  iVar3 = closePointToRect(*puVar2,puVar2[1],0xb,iVar3 + -0x14,0x28,0x28);
  if (iVar3 != 0) {
    pcVar5 = *(char **)(iVar9 + DAT_00045ffc);
    if (*pcVar5 < '\x10') {
      return;
    }
    cVar7 = *pcVar5 + -0x10;
    *pcVar5 = cVar7;
    sVar1 = *(short *)(cVar7 * 0x6a + iVar12);
    goto LAB_00045ed2;
  }
  iVar3 = isPad();
  if (iVar3 == 0) {
    iVar3 = 0x11a;
  }
  else {
    iVar3 = **(int **)(iVar9 + DAT_00046018) + 0x78;
  }
  iVar3 = closePointToRect(*puVar2,puVar2[1],0xd1,iVar3 + -0x14,0x28,0x28);
  if (iVar3 == 0) {
    iVar3 = closePointToRect(*puVar2,puVar2[1],**(int **)(iVar9 + DAT_00046028) + -0x24,
                             (**(int **)(iVar9 + DAT_00046018) -
                             (**(int **)(iVar9 + DAT_0004602c) >> 1)) + 4,0x1f,0x1f);
    if (iVar3 != 0) {
      setGamePlayStatus(4);
      changeInGameMenu(0x1c,0);
      play(0x1b,0);
      return;
    }
    if (**(int **)(iVar9 + DAT_00046004) != 1) {
      return;
    }
    if (*(short *)(**(char **)(iVar9 + DAT_00045ffc) * 0x6a + iVar12) < 0) {
      return;
    }
    buttonInfoWindowTouch2(**(int **)(iVar9 + DAT_00046030) + 10,0x1e);
    return;
  }
  cVar7 = *pcVar5;
  if (cVar7 == '\x01') {
    iVar3 = DAT_00046020;
LAB_00045f48:
    cVar6 = **(char **)(iVar9 + iVar3);
  }
  else {
    if (cVar7 == '\x02') {
      iVar3 = DAT_00046024;
      goto LAB_00045f48;
    }
    cVar6 = '\0';
    if (cVar7 == '\0') {
      iVar3 = DAT_0004601c;
      goto LAB_00045f48;
    }
  }
  pcVar5 = *(char **)(iVar9 + DAT_00045ffc);
  if (cVar6 + -0x10 <= (int)*pcVar5) {
    return;
  }
  cVar7 = *pcVar5 + '\x10';
  *pcVar5 = cVar7;
  sVar1 = *(short *)(cVar7 * 0x6a + iVar12);
LAB_00045ed2:
  if (-1 < sVar1) {
    puVar2 = *(undefined4 **)(iVar9 + DAT_00046004);
LAB_00045ede:
    *puVar2 = 1;
    setButtonInfoIndex(0);
    setDrawItemInfoStartY2(0x3e);
    **(int **)(iVar9 + DAT_00046008) = iVar12 + *pcVar5 * 0x6a;
  }
  return;
}

