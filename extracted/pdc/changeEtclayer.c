// changeEtclayer @ 000698fc

void changeEtclayer(int param_1,int param_2)

{
  if (*(byte *)(param_1 + 0x10) < 0x80) {
    freeMyEtclayer();
  }
  *(char *)(param_1 + 0x10) = (char)param_2;
  if (-1 < param_2) {
    loadMyEtclayer(param_1);
  }
  return;
}

