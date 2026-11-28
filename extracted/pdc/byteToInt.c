// byteToInt @ 0007be10

uint byteToInt(int param_1,int *param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = *param_2;
  iVar5 = param_1 + iVar6;
  cVar4 = *(char *)(iVar5 + 3);
  bVar3 = *(byte *)(param_1 + iVar6);
  bVar1 = *(byte *)(iVar5 + 2);
  bVar2 = *(byte *)(iVar5 + 1);
  *param_2 = iVar6 + 4;
  return cVar4 * 0x1000000 | (uint)bVar3 | (uint)bVar1 << 0x10 | (uint)bVar2 << 8;
}

