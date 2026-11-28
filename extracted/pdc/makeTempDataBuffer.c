// makeTempDataBuffer @ 0007b24c

void makeTempDataBuffer(int param_1)

{
  int iVar1;
  void *__dest;
  size_t __n;
  int iVar2;
  
  iVar1 = DAT_0007b290;
  iVar2 = *(int *)(DAT_0007b28c + 0x7b258);
  __n = param_1 - *(int *)(iVar2 + DAT_0007b290);
  __dest = (void *)(iVar2 + *(int *)(iVar2 + DAT_0007b290) + 0xc14);
  if (DAT_0007b298 < (int)__n) {
    memcpy(__dest,(void *)(iVar2 + DAT_0007b294),0x3ec);
    *(int *)(iVar2 + iVar1) = *(int *)(iVar2 + iVar1) + 0x3ec;
  }
  else {
    memcpy(__dest,(void *)(iVar2 + DAT_0007b294),__n);
    *(int *)(iVar2 + iVar1) = param_1;
  }
  return;
}

