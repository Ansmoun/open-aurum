// inGameMenuSetSystemTouch @ 0004459c

void inGameMenuSetSystemTouch(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  puVar1 = (undefined4 *)getTouchEvent();
  puVar2 = (undefined4 *)getButtonUIInfo();
  iVar5 = puVar2[4];
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    iVar3 = 0;
    do {
      iVar4 = closePointToRect(*puVar1,puVar1[1],puVar2[3],iVar5 + 8 + iVar3 * puVar2[8],*puVar2,
                               puVar2[1]);
      if (iVar4 != 0) {
        setSelectIndex(iVar3);
        iVar3 = 5;
        goto LAB_00044606;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 != 4);
    iVar3 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_00044610 + 0x445f4) + -0x1f,0,0x1f,
                             0x1f);
    if (iVar3 != 0) {
      iVar3 = 0x10;
LAB_00044606:
      pressTouchKeyEvent(-iVar3);
    }
  }
  return;
}

