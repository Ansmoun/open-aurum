// setUnitStatus @ 00068df0

void setUnitStatus(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  
  if (*(char *)(param_1 + 0x96) != param_2) {
    *(undefined2 *)(param_1 + 0xac) = 0;
  }
  *(char *)(param_1 + 0x96) = (char)param_2;
  if (param_2 == 5) {
    if (*(short *)(param_1 + 0xac) == 0) {
      pbVar4 = (byte *)(param_1 + 0xc9);
      bVar1 = *pbVar4;
      if ((bVar1 != 2) && (bVar1 != 4)) {
        *(byte *)(param_1 + 0xca) = bVar1;
        *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xcc);
        if (bVar1 < 8) {
          uVar3 = 1 << (uint)bVar1;
          if ((uVar3 & 0xb9) == 0) {
            if ((uVar3 & 6) == 0) {
              return;
            }
            *pbVar4 = 2;
            iVar2 = 10;
          }
          else {
            *pbVar4 = 4;
            iVar2 = DAT_00068ec8;
          }
          *(int *)(param_1 + 0xcc) = iVar2;
        }
      }
    }
  }
  else {
    if (param_2 < 6) {
      if (param_2 != 4) {
        return;
      }
    }
    else if (param_2 != 0xb) {
      if (param_2 != 0x2d) {
        return;
      }
      if (*(int *)(param_1 + 0xcc) == DAT_00068ec8) {
        *(undefined1 *)(param_1 + 0xc9) = 0;
        return;
      }
      return;
    }
    iVar2 = isHeroUnit(param_1);
    if (iVar2 != 0) {
      **(undefined1 **)(DAT_00068ec4 + 0x68e32) = 0;
    }
    if (((*(char *)(param_1 + 0x96) == '\x04') && (*(char *)(param_1 + 0x12) == '\n')) &&
       (iVar2 = decideRunByRandomRate(0x5a), iVar2 != 0)) {
      *(undefined4 *)(param_1 + 0x14) = 0;
    }
  }
  return;
}

