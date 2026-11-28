// getMultiObjectCount @ 00066a28

int getMultiObjectCount(int param_1)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    psVar1 = (short *)(iVar2 * 8 + *(int *)(DAT_00066a50 + 0x66a32));
    if (*psVar1 == param_1) {
      return (int)psVar1[1];
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 4);
  return 1;
}

