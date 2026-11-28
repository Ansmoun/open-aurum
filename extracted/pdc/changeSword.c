// changeSword @ 00069824

void changeSword(int param_1,int param_2)

{
  if (*(char *)(param_1 + 10) != -1) {
    freeMySword();
  }
  *(char *)(param_1 + 10) = (char)param_2;
  if (param_2 != -1) {
    loadMySword(param_1);
  }
  return;
}

