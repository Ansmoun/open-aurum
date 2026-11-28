// changeShield @ 000697c4

void changeShield(int param_1,int param_2)

{
  if (*(char *)(param_1 + 0xb) != -1) {
    freeMyShield();
  }
  *(char *)(param_1 + 0xb) = (char)param_2;
  if (param_2 != -1) {
    loadMyShield(param_1);
  }
  return;
}

