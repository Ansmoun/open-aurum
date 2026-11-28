// dialogTouch @ 0005aae8

undefined8 dialogTouch(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar3 = DAT_0005ab88 + 0x5aafc;
  if ((iVar2 == 0) && (**(int **)(iVar3 + DAT_0005ab8c) < 1)) {
    piVar4 = *(int **)(iVar3 + DAT_0005ab90);
    param_2 = 0x23;
    iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar4 + -0x4b,0,0x4b,0x23,param_3);
    if (iVar2 == 0) {
      param_1 = *piVar4;
      param_2 = **(undefined4 **)(iVar3 + DAT_0005ab94);
      iVar2 = closePointToRect(*puVar1,puVar1[1],0);
      if ((((iVar2 == 0) || (**(char **)(iVar3 + DAT_0005ab98) != '\0')) ||
          (**(char **)(iVar3 + DAT_0005ab9c) != '\0')) || (iVar2 = nextDialogSetting(), iVar2 == 0))
      goto LAB_0005ab84;
    }
    else {
      clearAllDialogEmoticon();
    }
    clearDialogBuffer();
    param_1 = **(int **)(iVar3 + DAT_0005aba4);
    putEvent(*(undefined4 *)(iVar3 + DAT_0005aba0),2,6,9);
    setGameStatusGamePlaying((int)**(char **)(iVar3 + DAT_0005aba8));
  }
LAB_0005ab84:
  return CONCAT44(param_2,param_1);
}

