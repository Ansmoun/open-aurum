// mainMenuHelpTouch @ 0003a238

void mainMenuHelpTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar7 = DAT_0003a30c + 0x3a24a;
  iVar4 = **(int **)(iVar7 + DAT_0003a310);
  iVar6 = **(int **)(iVar7 + DAT_0003a314);
  iVar2 = readyTouchPress();
  if (iVar2 != 0) {
    return;
  }
  iVar6 = iVar6 + 0x53;
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar4 + -0x41,iVar6,0x2d,0x2d);
  if (iVar2 != 0) {
    cVar8 = **(char **)(iVar7 + DAT_0003a31c);
    if (**(char **)(iVar7 + DAT_0003a318) == '\x01') {
      cVar3 = '$';
    }
    else {
      cVar3 = '#';
    }
    if (cVar8 != '\0') {
      cVar3 = cVar8 + -1;
    }
    **(char **)(iVar7 + DAT_0003a31c) = cVar3;
    return;
  }
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar4 + 0x14,iVar6,0x2d,0x2d);
  if (iVar2 == 0) {
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar7 + DAT_0003a320) + -0x1f,0,0x1f,0x1f)
    ;
    if (iVar2 == 0) {
      return;
    }
    setGameStatusGameMenu(7);
    **(undefined1 **)(iVar7 + DAT_0003a31c) = 3;
    play(0x1c,0);
    return;
  }
  pcVar5 = *(char **)(iVar7 + DAT_0003a31c);
  cVar8 = '\0';
  if (**(char **)(iVar7 + DAT_0003a318) == '\x01') {
    cVar3 = *pcVar5;
    if (cVar3 == '$') goto LAB_0003a2d4;
  }
  else {
    cVar3 = *pcVar5;
    if (cVar3 == '#') goto LAB_0003a2d4;
  }
  cVar8 = cVar3 + '\x01';
LAB_0003a2d4:
  *pcVar5 = cVar8;
  return;
}

