// changeHead @ 00069864

void changeHead(int param_1,int param_2)

{
  if (*(char *)(param_1 + 7) != -1) {
    freeMyHead();
  }
  *(char *)(param_1 + 7) = (char)param_2;
  if (param_2 != -1) {
    loadMyHead(param_1);
  }
  return;
}

