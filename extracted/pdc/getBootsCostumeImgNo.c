// getBootsCostumeImgNo @ 0006999c

int getBootsCostumeImgNo(uint param_1)

{
  if (0xe < (int)param_1) {
    param_1 = param_1 - 0x25 & 0xff;
  }
  return (int)(char)param_1;
}

