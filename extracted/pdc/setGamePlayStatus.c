// setGamePlayStatus @ 00032850

void setGamePlayStatus(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  **(int **)(DAT_00032878 + 0x3285a) = param_1;
  **(undefined1 **)(DAT_0003287c + 0x32862) = 0x19;
  if (param_1 == 4) {
    setUnitStatus(**(undefined4 **)(DAT_00032880 + 0x32870),0,0x19,
                  *(undefined4 **)(DAT_00032880 + 0x32870),param_4);
  }
  return;
}

