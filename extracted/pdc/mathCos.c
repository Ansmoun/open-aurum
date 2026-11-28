// mathCos @ 0007bc40

int mathCos(int param_1)

{
  if (param_1 < 0) {
    param_1 = param_1 + 0x167;
  }
  else if (DAT_0007bc60 < param_1) {
    param_1 = param_1 + -0x168;
  }
  return (int)*(short *)(param_1 * 2 + *(int *)(DAT_0007bc64 + 0x7bc5c));
}

