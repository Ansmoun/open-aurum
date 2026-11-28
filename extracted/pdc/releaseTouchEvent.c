// releaseTouchEvent @ 0003318c

void releaseTouchEvent(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = DAT_000331ec + 0x33198;
  if (**(char **)(iVar1 + DAT_000331f0) != '\0') {
    param_1 = __divsi3(param_1 * **(int **)(iVar1 + DAT_000331f4),
                       **(undefined4 **)(iVar1 + DAT_000331f8));
    param_2 = __divsi3(param_2 * **(int **)(iVar1 + DAT_000331fc),
                       **(undefined4 **)(iVar1 + DAT_00033200));
  }
  releaseGameTouchEvent(param_1,param_2);
  iVar1 = isPad();
  if (iVar1 == 0) {
    gamePlayingReleaseTouch(param_1,param_2);
  }
  else {
    gamePlayingReleaseTouch4iPad(param_1,param_2);
  }
  return;
}

