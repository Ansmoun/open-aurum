// mathSin @ 0007bc68

int mathSin(int param_1)

{
  if (param_1 < 0) {
    param_1 = param_1 + 0x167;
  }
  else if (DAT_0007bc88 < param_1) {
    param_1 = param_1 + -0x168;
  }
  return (int)*(short *)(param_1 * 2 + *(int *)(DAT_0007bc8c + 0x7bc84));
}

