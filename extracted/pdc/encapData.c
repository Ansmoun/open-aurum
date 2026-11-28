// encapData @ 0005cd5c

void encapData(undefined1 *param_1,uint param_2)

{
  byte bVar1;
  char cVar2;
  int extraout_r1;
  uint uVar3;
  int iVar4;
  byte bVar5;
  int local_1c [2];
  
  local_1c[0] = 0;
  uVar3 = DAT_0005cdc8 & param_2;
  if ((int)uVar3 < 0) {
    uVar3 = (uVar3 - 1 | DAT_0005cdcc) + 1;
  }
  *param_1 = (char)uVar3;
  cVar2 = getRandom(0x7f);
  param_1[1] = cVar2 + '\x01';
  cVar2 = getRandom(0x7f);
  param_1[2] = cVar2 + '\x01';
  local_1c[0] = 4;
  bVar5 = 0;
  intToByte((int)param_2 >> 8,param_1,local_1c);
  for (iVar4 = local_1c[0]; iVar4 < (int)param_2; iVar4 = iVar4 + 1) {
    bVar1 = param_1[iVar4];
    bVar5 = bVar5 ^ bVar1;
    __aeabi_idivmod(iVar4,3);
    param_1[iVar4] = param_1[extraout_r1] ^ bVar1 ^ (byte)iVar4;
  }
  param_1[3] = bVar5;
  return;
}

