// optionDataTouch @ 0003d7e8

void optionDataTouch(undefined1 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar6 = **(int **)(DAT_0003d8ac + 0x3d7fa);
  iVar4 = **(int **)(DAT_0003d8b0 + 0x3d802);
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    iVar5 = iVar4 + -0x48;
    iVar2 = 0;
    do {
      iVar3 = closePointToRect(*puVar1,puVar1[1],iVar6 + 0x28,iVar5,0x46,0x1e);
      if (iVar3 != 0) {
        iVar4 = 5;
        *param_1 = (char)iVar2;
        goto LAB_0003d8a0;
      }
      iVar2 = iVar2 + 1;
      iVar5 = iVar5 + 0x24;
    } while (iVar2 != 5);
    if (((**(char **)(DAT_0003d8b4 + 0x3d84a) == '\t') && (iVar2 = isPad(), iVar2 != 0)) &&
       (iVar2 = closePointToRect(*puVar1,puVar1[1],iVar6 + -10,iVar4 + 0x6c,0x78,0x1e), iVar2 != 0))
    {
      changeInGameMenu(0x25,0);
      return;
    }
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0003d8b8 + 0x3d88a) + -0x1f,0,0x1f,
                             0x1f);
    if (iVar2 != 0) {
      iVar4 = 0x10;
LAB_0003d8a0:
      pressTouchKeyEvent(-iVar4);
    }
  }
  return;
}

