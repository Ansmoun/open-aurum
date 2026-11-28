// makeWriteDataBuffer @ 0007b200

void makeWriteDataBuffer(int param_1)

{
  int iVar1;
  void *__src;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_0007b244;
  iVar2 = *(int *)(DAT_0007b240 + 0x7b20c);
  iVar3 = *(int *)(iVar2 + DAT_0007b244);
  __src = (void *)(iVar2 + iVar3 + 0xc14);
  if (DAT_0007b248 < param_1 - iVar3) {
    memcpy((void *)(iVar2 + 0x24),__src,0x3ec);
    *(int *)(iVar2 + iVar1) = iVar3 + 0x3ec;
  }
  else {
    memcpy((void *)(iVar2 + 0x24),__src,param_1 - iVar3);
    *(int *)(iVar2 + iVar1) = param_1;
  }
  return;
}

