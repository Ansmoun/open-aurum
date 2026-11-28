// setDamagePrint @ 000566c0

void setDamagePrint(byte param_1,undefined2 param_2,short param_3,undefined4 param_4)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  pbVar2 = *(byte **)(DAT_00056730 + 0x566ca);
  pbVar3 = pbVar2;
  do {
    if (0x7f < *pbVar3) {
      iVar4 = iVar5 * 0xc;
      pbVar2[iVar4] = param_1;
      *(undefined2 *)(pbVar2 + iVar4 + 2) = param_2;
      *(short *)(pbVar2 + iVar4 + 4) = param_3 + -0x28;
      bVar1 = pbVar2[iVar4];
      if ((((bVar1 == 4) || (bVar1 == 2)) || (bVar1 == 7)) || (bVar1 == 9)) {
        *(short *)(pbVar2 + iVar5 * 0xc + 4) = param_3 + -0x14;
      }
      iVar4 = iVar5 * 0xc;
      pbVar2[iVar4 + 6] = 8;
      if (pbVar2[iVar4] == 9) {
        pbVar2[iVar4 + 6] = 5;
      }
      *(undefined4 *)(pbVar2 + iVar5 * 0xc + 8) = param_4;
      return;
    }
    iVar5 = iVar5 + 1;
    pbVar3 = pbVar3 + 0xc;
  } while (iVar5 != 0x14);
  return;
}

