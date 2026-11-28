// isCardAll @ 00074fdc

undefined4 isCardAll(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(short *)(*(int *)(DAT_00075000 + 0x74fe8) + iVar1) < 0) {
      return 0;
    }
    iVar1 = iVar1 + 0x6a;
  } while (iVar1 != 0x27c0);
  return 1;
}

