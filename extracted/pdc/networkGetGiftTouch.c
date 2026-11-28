// networkGetGiftTouch @ 0002f910

void networkGetGiftTouch(void)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  puVar1 = (undefined4 *)getTouchEvent();
  piVar2 = (int *)getBoxUIInfo();
  puVar3 = (undefined4 *)getButtonUIInfo();
  iVar4 = getGetGiftListStruct();
  iVar7 = puVar3[4];
  iVar5 = readyTouchPress();
  iVar6 = 0;
  if (iVar5 == 0) {
    while( true ) {
      if (*(int *)(iVar4 + 0xc) <= iVar6) break;
      iVar5 = closePointToRect(*puVar1,puVar1[1],puVar3[3],iVar7 + 0x14 + iVar6 * puVar3[8],*puVar3,
                               puVar3[1]);
      if (iVar5 != 0) {
        setSelectIndex(iVar6);
        iVar4 = 5;
        goto LAB_0002f9d2;
      }
      iVar6 = iVar6 + 1;
    }
    iVar6 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + 0x23,piVar2[3] + piVar2[1] + -0x23,0x14,
                             0x14);
    if (iVar6 == 0) {
      iVar6 = closePointToRect(*puVar1,puVar1[1],piVar2[2] + *piVar2 + -0x37,
                               piVar2[3] + piVar2[1] + -0x23,0x14,0x14);
      iVar4 = 4;
      if (iVar6 == 0) {
        iVar6 = closePointToRect(*puVar1,puVar1[1],**(int **)(DAT_0002f9dc + 0x2f9c0) + -0x1f,0,0x1f
                                 ,0x1f);
        if (iVar6 == 0) {
          return;
        }
        iVar4 = 0x10;
      }
    }
    else {
      iVar4 = 3;
    }
LAB_0002f9d2:
    pressTouchKeyEvent(-iVar4);
  }
  return;
}

