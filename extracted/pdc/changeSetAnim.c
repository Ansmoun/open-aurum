// changeSetAnim @ 00069804

void changeSetAnim(int param_1,int param_2)

{
  if (*(short *)(param_1 + 4) != -1) {
    freeMyAnim();
  }
  *(short *)(param_1 + 4) = (short)param_2;
  if (param_2 != -1) {
    loadMyAnim(param_1);
  }
  return;
}

