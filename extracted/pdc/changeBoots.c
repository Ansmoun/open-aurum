// changeBoots @ 000698de

void changeBoots(int param_1,int param_2)

{
  if (*(byte *)(param_1 + 0xf) < 0x80) {
    freeMyBoots();
  }
  *(char *)(param_1 + 0xf) = (char)param_2;
  if (-1 < param_2) {
    loadMyBoots(param_1);
  }
  return;
}

