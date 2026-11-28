// setSendGiftPhoneNumber @ 0002ef28

void setSendGiftPhoneNumber(undefined1 param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  
  iVar2 = DAT_0002ef7c;
  iVar3 = DAT_0002ef74 + 0x2ef32;
  pbVar4 = *(byte **)(iVar3 + DAT_0002ef78);
  if (param_2 == 0) {
    bVar1 = *pbVar4;
    if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) {
      return;
    }
    *pbVar4 = bVar1 - 1;
    iVar3 = *(int *)(iVar3 + iVar2);
    iVar2 = (int)(char)(bVar1 - 1);
  }
  else {
    bVar1 = *pbVar4;
    if (10 < (char)bVar1) {
      return;
    }
    iVar2 = *(int *)(iVar3 + DAT_0002ef7c);
    *pbVar4 = bVar1 + 1;
    *(undefined1 *)(iVar2 + (char)bVar1) = param_1;
    iVar3 = (int)(char)(bVar1 + 1);
  }
  *(undefined1 *)(iVar3 + iVar2) = 0;
  return;
}

