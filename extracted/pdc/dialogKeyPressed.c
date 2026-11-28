// dialogKeyPressed @ 0005abac

undefined8 dialogKeyPressed(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 local_10;
  
  iVar2 = DAT_0005ac30 + 0x5abb6;
  local_10 = param_1;
  if (((**(char **)(iVar2 + DAT_0005ac34) == '\0') || (0 < **(int **)(iVar2 + DAT_0005ac38))) ||
     (((**(char **)(iVar2 + DAT_0005ac3c) != '\0' || (**(char **)(iVar2 + DAT_0005ac44) != '\0')) &&
      (**(int **)(iVar2 + DAT_0005ac40) != 0x23)))) goto LAB_0005ac2e;
  iVar1 = **(int **)(iVar2 + DAT_0005ac40);
  if (iVar1 == 0x23) {
    clearAllDialogEmoticon();
  }
  else {
    if (iVar1 < 0x24) {
      if (iVar1 != -5) goto LAB_0005ac2e;
    }
    else if ((iVar1 != 0x35) && (iVar1 != 0x84)) goto LAB_0005ac2e;
    iVar1 = nextDialogSetting();
    if (iVar1 == 0) goto LAB_0005ac2e;
  }
  clearDialogBuffer();
  local_10 = **(undefined4 **)(iVar2 + DAT_0005ac4c);
  putEvent(*(undefined4 *)(iVar2 + DAT_0005ac48),2,6,9);
  setGameStatusGamePlaying((int)**(char **)(iVar2 + DAT_0005ac50));
LAB_0005ac2e:
  return CONCAT44(param_2,local_10);
}

