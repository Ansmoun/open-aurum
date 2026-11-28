// changeBody @ 000697e4

void changeBody(int param_1,int param_2)

{
  if (*(short *)(param_1 + 8) != -1) {
    freeMyBody();
  }
  *(short *)(param_1 + 8) = (short)param_2;
  if (param_2 != -1) {
    loadMyBody(param_1);
  }
  return;
}

