// changeHelmet @ 00069844

void changeHelmet(int param_1,int param_2)

{
  if (*(char *)(param_1 + 6) != -1) {
    freeMyHelmet();
  }
  *(char *)(param_1 + 6) = (char)param_2;
  if (param_2 != -1) {
    loadMyHelmet(param_1);
  }
  return;
}

