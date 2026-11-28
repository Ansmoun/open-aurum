// setNewTarget @ 0006a870

void setNewTarget(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  if (param_2 == 1) {
    if ((*(short *)(param_1 + 0xa0) == 1) && (*(short *)(param_1 + 0xa2) == param_3)) {
      return;
    }
    *(short *)(param_1 + 0xa0) = 1;
    *(short *)(param_1 + 0xa2) = (short)param_3;
  }
  else {
    if (param_2 != 2) {
      if (param_2 == 0) {
        *(undefined2 *)(param_1 + 0xa0) = 0;
        *(undefined1 *)(param_1 + 0x97) = param_5;
        *(undefined2 *)(param_1 + 0xb4) = 0;
        return;
      }
      return;
    }
    if (((*(short *)(param_1 + 0xa0) == 2) && (*(short *)(param_1 + 0xa2) == param_3)) &&
       (*(short *)(param_1 + 0xa4) == param_4)) {
      return;
    }
    *(short *)(param_1 + 0xa0) = 2;
    *(short *)(param_1 + 0xa2) = (short)param_3;
    *(short *)(param_1 + 0xa4) = (short)param_4;
  }
  *(undefined2 *)(param_1 + 0xb4) = 0;
  return;
}

