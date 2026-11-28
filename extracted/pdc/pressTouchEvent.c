// pressTouchEvent @ 00033104

void pressTouchEvent(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_00033174 + 0x33110;
  iVar1 = checkReturnKey();
  if (iVar1 == 0) {
    if (**(char **)(iVar2 + DAT_00033178) != '\0') {
      param_1 = __divsi3(param_1 * **(int **)(iVar2 + DAT_0003317c),
                         **(undefined4 **)(iVar2 + DAT_00033180));
      param_2 = __divsi3(param_2 * **(int **)(iVar2 + DAT_00033184),
                         **(undefined4 **)(iVar2 + DAT_00033188));
    }
    iVar1 = readyTouchPress();
    if (iVar1 != 0) {
      pressGameTouchEvent(param_1,param_2);
      iVar1 = isPad();
      if (iVar1 == 0) {
        gamePlayingPressTouch(param_1,param_2);
      }
      else {
        gamePlayingPressTouch4iPad(param_1,param_2,0);
      }
    }
  }
  return;
}

