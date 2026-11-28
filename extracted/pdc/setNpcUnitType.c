// setNpcUnitType @ 00069724

void setNpcUnitType(int param_1,int param_2)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x96) = 0;
  *(undefined1 *)(param_1 + 0x97) = 0;
  iVar1 = DAT_00069758;
  *(short *)(param_1 + 2) = (short)param_2;
  *(char *)(param_1 + 0x12) = (char)*(undefined2 *)(*(int *)(iVar1 + 0x6973a) + param_2 * 0x1a);
  *(undefined2 *)(param_1 + 0xa6) = 2;
  *(undefined1 *)(param_1 + 0xc9) = 0;
  *(undefined1 *)(param_1 + 0x82) = 0;
  setUnitImageNumber();
  return;
}

