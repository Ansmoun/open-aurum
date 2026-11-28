// changeLefthand @ 000698c0

void changeLefthand(int param_1,int param_2)

{
  if (*(byte *)(param_1 + 0xe) < 0x80) {
    freeMyLefthand();
  }
  *(char *)(param_1 + 0xe) = (char)param_2;
  if (-1 < param_2) {
    loadMyLefthand(param_1);
  }
  return;
}

