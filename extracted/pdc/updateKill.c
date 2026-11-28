// updateKill @ 0006b078

void updateKill(void)

{
  byte bVar1;
  short sVar2;
  short *psVar3;
  byte *pbVar4;
  int iVar5;
  short *psVar6;
  
  iVar5 = DAT_0006b0fc + 0x6b084;
  psVar6 = *(short **)(iVar5 + DAT_0006b100);
  psVar3 = *(short **)(iVar5 + DAT_0006b104);
  sVar2 = *psVar6;
  if (0 < sVar2) {
    pbVar4 = *(byte **)(iVar5 + DAT_0006b108);
    bVar1 = *pbVar4;
    *pbVar4 = bVar1 - 1;
    if ((int)((uint)(byte)(bVar1 - 1) * 0x1000000) < 1) {
      *pbVar4 = 0;
      *psVar3 = sVar2 + -1;
      *psVar6 = 0;
    }
  }
  pbVar4 = *(byte **)(iVar5 + DAT_0006b10c);
  if (*psVar3 < 1) {
    *pbVar4 = 0xff;
  }
  bVar1 = **(byte **)(iVar5 + DAT_0006b110);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    **(byte **)(iVar5 + DAT_0006b110) = bVar1 - 1;
  }
  bVar1 = **(byte **)(iVar5 + DAT_0006b114);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    **(byte **)(iVar5 + DAT_0006b114) = bVar1 - 1;
  }
  bVar1 = **(byte **)(iVar5 + DAT_0006b118);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    **(byte **)(iVar5 + DAT_0006b118) = bVar1 - 1;
  }
  bVar1 = *pbVar4;
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    *pbVar4 = bVar1 - 1;
  }
  return;
}

