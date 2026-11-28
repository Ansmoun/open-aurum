// miniMapTouch @ 00049bd4

undefined8 miniMapTouch(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar5 = DAT_00049c5c + 0x49be2;
  iVar2 = readyTouchPress();
  if (iVar2 == 0) {
    piVar6 = *(int **)(iVar5 + DAT_00049c64);
    param_1 = 0x104;
    param_2 = 0x104;
    iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar5 + DAT_00049c60) + -0x82,
                             *piVar6 + -0x82,0x104,0x104,param_3);
    if (iVar2 == 0) {
      param_1 = 0x1f;
      param_2 = 0x1f;
      iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar5 + DAT_00049c6c) + -0x24,
                               (*piVar6 - (**(int **)(iVar5 + DAT_00049c70) >> 1)) + 4,0x1f,0x1f,
                               param_3);
      if (iVar2 == 0) goto LAB_00049c58;
      setGamePlayStatus(2);
      play(0x1b,0);
      cVar3 = '\x02';
      pcVar4 = *(char **)(iVar5 + DAT_00049c74);
    }
    else {
      pcVar4 = *(char **)(iVar5 + DAT_00049c68);
      cVar3 = '\x01' - (*pcVar4 == '\x01');
    }
    *pcVar4 = cVar3;
  }
LAB_00049c58:
  return CONCAT44(param_2,param_1);
}

