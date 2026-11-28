// itemUseFirstIdx @ 00075344

int itemUseFirstIdx(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  iVar2 = 0;
  cVar1 = '\0';
  do {
    if (param_2 <= cVar1) {
      cVar1 = -1;
LAB_00075374:
      return (int)cVar1;
    }
    iVar2 = iVar2 + -0x6a;
    if (*(short *)(param_1 + param_2 * 0x6a + iVar2) == param_3) {
      cVar1 = ((char)param_2 + -1) - cVar1;
      goto LAB_00075374;
    }
    cVar1 = cVar1 + '\x01';
  } while( true );
}

