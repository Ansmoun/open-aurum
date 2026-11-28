// getNewItem @ 00074df4

int getNewItem(int param_1)

{
  uint uVar1;
  char *pcVar2;
  short *psVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  uint uVar10;
  char *local_28;
  
  iVar7 = DAT_00074ee8 + 0x74e02;
  sVar8 = *(short *)(**(int **)(iVar7 + DAT_00074eec) + 0x90);
  if (100 < sVar8) {
    sVar8 = sVar8 + -100;
  }
  uVar10 = 10;
  iVar6 = 0;
  pcVar4 = *(char **)(iVar7 + DAT_00074ef0);
  do {
    while( true ) {
      iVar5 = 0;
      pcVar2 = pcVar4;
      do {
        if ((*pcVar2 == param_1) && ((byte)pcVar2[1] - 3 < 2)) {
          iVar9 = (int)*(short *)(iVar5 + *(int *)(iVar7 + DAT_00074ef4) + 6) - (int)sVar8;
          uVar1 = iVar9 >> 0x1f;
          uVar1 = iVar9 + uVar1 ^ uVar1;
          iVar6 = iVar6 + (((int)uVar10 >> 0x1f) - ((int)uVar1 >> 0x1f)) + (uint)(uVar1 <= uVar10);
        }
        iVar5 = iVar5 + 0x1a;
        pcVar2 = pcVar2 + 9;
      } while (iVar5 != DAT_00074ef8);
      if (0 < iVar6) break;
      uVar10 = uVar10 + 1;
      if (200 < (int)uVar10) {
        return 0;
      }
    }
    iVar5 = getRandom(iVar6);
    iVar6 = 0;
    psVar3 = (short *)(*(int *)(iVar7 + DAT_00074ef4) + 6);
    iVar9 = 0;
    local_28 = pcVar4;
    do {
      if ((((*local_28 == param_1) && ((byte)local_28[1] - 3 < 2)) &&
          (uVar1 = (int)*psVar3 - (int)sVar8 >> 0x1f,
          (int)(((int)*psVar3 - (int)sVar8) + uVar1 ^ uVar1) <= (int)uVar10)) &&
         (iVar6 = iVar6 + 1, iVar5 + 1 == iVar6)) {
        return iVar9;
      }
      iVar9 = iVar9 + 1;
      psVar3 = psVar3 + 0xd;
      local_28 = local_28 + 9;
    } while (iVar9 != 0x364);
  } while( true );
}

