// dragTouchEvent @ 00033204

void dragTouchEvent(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00033270 + 0x33210;
  iVar1 = checkReturnKey();
  if (iVar1 == 0) {
    if (**(char **)(iVar2 + DAT_00033274) != '\0') {
      param_1 = __divsi3(param_1 * **(int **)(iVar2 + DAT_00033278),
                         **(undefined4 **)(iVar2 + DAT_0003327c));
      param_2 = __divsi3(param_2 * **(int **)(iVar2 + DAT_00033280),
                         **(undefined4 **)(iVar2 + DAT_00033284));
    }
    dragGameTouchEvent(param_1,param_2);
    iVar1 = isPad();
    if (iVar1 == 0) {
      gamePlayingPressTouch(param_1,param_2,1);
    }
    else {
      gamePlayingPressTouch4iPad(param_1,param_2,1);
    }
  }
  return;
}

