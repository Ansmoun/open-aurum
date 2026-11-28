// updateDamagePrint @ 00056734

void updateDamagePrint(void)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  uint uVar8;
  int iVar9;
  
  iVar9 = 0;
  uVar3 = 0;
  pbVar6 = *(byte **)(DAT_000567c0 + 0x56740);
  pbVar7 = pbVar6;
  do {
    bVar2 = *pbVar7;
    uVar8 = uVar3 & 0xff;
    if ((char)bVar2 < '\0') {
      return;
    }
    if ((9 < bVar2) || ((1 << (uint)bVar2 & DAT_000567c4) == 0)) {
      *(short *)(pbVar7 + 4) = *(short *)(pbVar7 + 4) + -6;
    }
    bVar2 = pbVar7[6];
    pbVar7[6] = bVar2 - 1;
    if ((int)((uint)(byte)(bVar2 - 1) << 0x18) < 0) {
      *pbVar7 = 0xff;
      if (uVar8 == 0x13) {
        return;
      }
      pbVar4 = pbVar6 + (uVar3 + 1) * 0xc;
      pbVar5 = pbVar6 + uVar3 * 0xc;
      do {
        *pbVar5 = *pbVar4;
        uVar8 = uVar8 + 1 & 0xff;
        *(undefined2 *)(pbVar5 + 2) = *(undefined2 *)(pbVar4 + 2);
        *(undefined2 *)(pbVar5 + 4) = *(undefined2 *)(pbVar4 + 4);
        pbVar1 = pbVar4 + 6;
        pbVar4 = pbVar4 + 0xc;
        pbVar5[6] = *pbVar1;
        *(undefined4 *)(pbVar5 + 8) = *(undefined4 *)(pbVar5 + 0x14);
        pbVar5 = pbVar5 + 0xc;
      } while (uVar8 != 0x13);
      pbVar6[0xe4] = 0xff;
    }
    iVar9 = iVar9 + 0xc;
    uVar3 = uVar3 + 1;
    pbVar7 = pbVar7 + 0xc;
  } while (iVar9 != 0xf0);
  return;
}

