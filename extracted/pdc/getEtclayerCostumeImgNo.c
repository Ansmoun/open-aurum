// getEtclayerCostumeImgNo @ 000699ac

int getEtclayerCostumeImgNo(uint param_1)

{
  if (0xe < (int)param_1) {
    param_1 = param_1 - 0x27 & 0xff;
  }
  return (int)(char)param_1;
}

