// updateCriticalPrint @ 00056bd4

void updateCriticalPrint(void)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  
  iVar10 = 0;
  uVar3 = 0;
  pbVar6 = *(byte **)(DAT_00056c54 + 0x56be0);
  pbVar7 = pbVar6;
  do {
    uVar8 = uVar3 & 0xff;
    if (0x7f < *pbVar7) {
      return;
    }
    bVar2 = pbVar7[6];
    pbVar7[6] = bVar2 - 1;
    if ((int)((uint)(byte)(bVar2 - 1) << 0x18) < 0) {
      *pbVar7 = 0xff;
      if (uVar8 == 9) {
        return;
      }
      pbVar4 = pbVar6 + (uVar3 + 1) * 0xc;
      pbVar5 = pbVar6 + uVar3 * 0xc;
      do {
        uVar9 = uVar8 + 1;
        *pbVar5 = *pbVar4;
        uVar8 = uVar9 & 0xff;
        *(undefined2 *)(pbVar5 + 2) = *(undefined2 *)(pbVar4 + 2);
        *(undefined2 *)(pbVar5 + 4) = *(undefined2 *)(pbVar4 + 4);
        pbVar1 = pbVar4 + 6;
        pbVar4 = pbVar4 + 0xc;
        pbVar5[6] = *pbVar1;
        *(undefined4 *)(pbVar5 + 8) = *(undefined4 *)(pbVar5 + 0x14);
        pbVar5 = pbVar5 + 0xc;
      } while ((char)uVar9 < '\t');
      pbVar6[0x6c] = 0xff;
    }
    iVar10 = iVar10 + 0xc;
    uVar3 = uVar3 + 1;
    pbVar7 = pbVar7 + 0xc;
  } while (iVar10 != 0x78);
  return;
}

