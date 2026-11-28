// getItemIdInShop @ 00075dd0

/* getItemIdInShop(signed char, signed char) */

int getItemIdInShop(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short sVar5;
  char *pcVar6;
  short sVar7;
  uint uVar8;
  int iVar9;
  int *piVar10;
  char *pcVar11;
  
  iVar9 = DAT_00075ee8 + 0x75dde;
  if (-1 < param_1) {
    piVar10 = *(int **)(iVar9 + DAT_00075eec);
    iVar1 = __divsi3((int)*(short *)(*piVar10 + 0x90),0xf);
    iVar2 = getRandom(7);
    iVar2 = (iVar1 + 1) * 0xf + iVar2;
    sVar5 = *(short *)(*piVar10 + 0x90);
    iVar1 = getRandom(2);
    if (iVar2 < 100) {
      iVar3 = __divsi3((int)sVar5,0xf);
      uVar8 = (iVar3 * 0xf - iVar1) - 2;
      uVar8 = uVar8 & (int)~uVar8 >> 0x1f;
    }
    else {
      iVar2 = 99;
      uVar8 = 0x5a;
    }
    pcVar11 = *(char **)(iVar9 + DAT_00075ef0);
    iVar1 = 0;
    sVar5 = 0;
    pcVar6 = pcVar11;
    do {
      if ((((*pcVar6 == param_1) && (pcVar6[1] == param_2)) &&
          (iVar3 = (int)*(short *)(iVar1 + *(int *)(iVar9 + DAT_00075ef8) + 6), (int)uVar8 <= iVar3)
          ) && (iVar3 <= iVar2)) {
        sVar5 = sVar5 + 1;
      }
      iVar1 = iVar1 + 0x1a;
      pcVar6 = pcVar6 + 9;
    } while (iVar1 != DAT_00075ef4);
    if (sVar5 != 0) {
      iVar1 = getRandom((int)sVar5);
      sVar5 = 0;
      psVar4 = (short *)(*(int *)(iVar9 + DAT_00075ef8) + 6);
      sVar7 = 0;
      do {
        if ((*pcVar11 == param_1) && (pcVar11[1] == param_2)) {
          if (((int)uVar8 <= (int)*psVar4) && (*psVar4 <= iVar2)) {
            sVar5 = sVar5 + 1;
          }
          if (iVar1 + 1 == (int)sVar5) goto LAB_00075ede;
        }
        sVar7 = sVar7 + 1;
        pcVar11 = pcVar11 + 9;
        psVar4 = psVar4 + 0xd;
      } while (sVar7 != 0x364);
    }
  }
  sVar7 = (short)DAT_00075efc;
LAB_00075ede:
  return (int)sVar7;
}

