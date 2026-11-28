// getRighthandCostumeImgNo @ 0006997c

int getRighthandCostumeImgNo(uint param_1)

{
  if (0xe < (int)param_1) {
    param_1 = param_1 - 0x14 & 0xff;
  }
  return (int)(char)param_1;
}

