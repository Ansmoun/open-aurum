// decapData @ 0005d4a0

bool decapData(char *param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  int extraout_r1;
  int iVar3;
  byte bVar4;
  bool bVar5;
  int local_1c [2];
  
  bVar5 = false;
  if (7 < param_2) {
    iVar3 = (int)*param_1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0x100;
    }
    local_1c[0] = 4;
    iVar2 = byteToInt(param_1,local_1c);
    iVar3 = iVar3 + iVar2 * 0x100;
    bVar5 = false;
    if (iVar3 == param_2) {
      bVar4 = 0;
      for (iVar2 = local_1c[0]; iVar2 < iVar3; iVar2 = iVar2 + 1) {
        __aeabi_idivmod(iVar2,3);
        bVar1 = param_1[iVar2] ^ (byte)iVar2 ^ param_1[extraout_r1];
        param_1[iVar2] = bVar1;
        bVar4 = bVar4 ^ bVar1;
      }
      bVar5 = param_1[3] == bVar4;
    }
  }
  return bVar5;
}

