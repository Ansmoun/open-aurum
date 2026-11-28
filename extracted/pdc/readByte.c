// readByte @ 0007bdbe

int readByte(int param_1,int *param_2)

{
  char cVar1;
  
  cVar1 = *(char *)(param_1 + *param_2);
  *param_2 = *param_2 + 1;
  return (int)cVar1;
}

