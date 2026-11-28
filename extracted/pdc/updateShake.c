// updateShake @ 00058fa8

void updateShake(void)

{
  byte bVar1;
  short *psVar2;
  char *pcVar3;
  
  psVar2 = *(short **)(updateShake + DAT_00058fec + 6);
  pcVar3 = *(char **)(DAT_00058ff0 + 0x58fbc);
  if (0 < *psVar2) {
    *psVar2 = *psVar2 + -1;
    *pcVar3 = '\0';
  }
  if ((*pcVar3 != '\0') &&
     (bVar1 = **(byte **)(DAT_00058ff4 + 0x58fd4) - 1, **(byte **)(DAT_00058ff4 + 0x58fd4) = bVar1,
     (int)((uint)bVar1 << 0x18) < 0)) {
    *pcVar3 = '\0';
    *psVar2 = 0x1e;
  }
  return;
}

