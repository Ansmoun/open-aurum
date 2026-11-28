// getItemUseDataType @ 000730f8

int getItemUseDataType(int param_1)

{
  char cVar1;
  short *psVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    psVar2 = (short *)(iVar3 * 8 + *(int *)(DAT_00073120 + 0x73102));
    if (*psVar2 == param_1) {
      cVar1 = (char)psVar2[1];
      goto LAB_0007311a;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 0x22);
  cVar1 = -1;
LAB_0007311a:
  return (int)cVar1;
}

