// getLefthandCostumeImgNo @ 0006998c

int getLefthandCostumeImgNo(uint param_1)

{
  if (0xe < (int)param_1) {
    param_1 = param_1 - 0x23 & 0xff;
  }
  return (int)(char)param_1;
}

