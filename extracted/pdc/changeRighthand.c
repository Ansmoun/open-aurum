// changeRighthand @ 000698a2

void changeRighthand(int param_1,int param_2)

{
  if (*(byte *)(param_1 + 0xd) < 0x80) {
    freeMyRighthand();
  }
  *(char *)(param_1 + 0xd) = (char)param_2;
  if (-1 < param_2) {
    loadMyRighthand(param_1);
  }
  return;
}

