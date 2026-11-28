// inGameMenuHelpTouch @ 00046218

void inGameMenuHelpTouch(void)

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
  iVar7 = DAT_000462ec + 0x4622a;
  iVar4 = **(int **)(iVar7 + DAT_000462f0);
  iVar6 = **(int **)(iVar7 + DAT_000462f4);
  iVar2 = readyTouchPress();
  if (iVar2 != 0) {
    return;
  }
  iVar6 = iVar6 + 0x56;
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar4 + -0x41,iVar6,0x2d,0x2d);
  if (iVar2 != 0) {
    cVar8 = **(char **)(iVar7 + DAT_000462fc);
    if (**(char **)(iVar7 + DAT_000462f8) == '\x01') {
      cVar3 = '$';
    }
    else {
      cVar3 = '#';
    }
    if (cVar8 != '\0') {
      cVar3 = cVar8 + -1;
    }
    **(char **)(iVar7 + DAT_000462fc) = cVar3;
    return;
  }
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar4 + 0x14,iVar6,0x2d,0x2d);
  if (iVar2 == 0) {
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar7 + DAT_00046300) + -0x1f,0,0x1f,0x1f)
    ;
    if (iVar2 == 0) {
      return;
    }
    changeInGameMenu(7,0);
    saveOption();
    play(0x1c,0);
    return;
  }
  pcVar5 = *(char **)(iVar7 + DAT_000462fc);
  cVar8 = '\0';
  if (**(char **)(iVar7 + DAT_000462f8) == '\x01') {
    cVar3 = *pcVar5;
    if (cVar3 == '$') goto LAB_000462b4;
  }
  else {
    cVar3 = *pcVar5;
    if (cVar3 == '#') goto LAB_000462b4;
  }
  cVar8 = cVar3 + '\x01';
LAB_000462b4:
  *pcVar5 = cVar8;
  return;
}

