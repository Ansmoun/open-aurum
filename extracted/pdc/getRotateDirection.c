// getRotateDirection @ 00070dfe

void getRotateDirection(int param_1,int param_2)

{
  param_2 = param_2 + param_1;
  while( true ) {
    for (; param_2 = (int)(char)param_2, 7 < param_2; param_2 = param_2 + -8) {
    }
    if (-1 < param_2) break;
    param_2 = param_2 + 8;
  }
  return;
}

