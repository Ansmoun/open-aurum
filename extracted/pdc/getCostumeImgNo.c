// getCostumeImgNo @ 0006991c

int getCostumeImgNo(int param_1)

{
  char cVar1;
  
  cVar1 = '\0';
  if (-1 < param_1) {
    cVar1 = *(char *)(*(int *)(DAT_00069938 + 0x6992c) + param_1 * 0x1a + 4);
  }
  return (int)cVar1;
}

