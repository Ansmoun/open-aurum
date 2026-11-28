// initDefenseMode @ 00063b04

void initDefenseMode(void)

{
  short sVar1;
  short sVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = DAT_00063b80 + 0x63b10;
  iVar5 = 0;
  **(undefined2 **)(iVar6 + DAT_00063b84) = 0;
  **(undefined2 **)(iVar6 + DAT_00063b88) = 0;
  **(undefined2 **)(iVar6 + DAT_00063b8c) = 1;
  **(undefined2 **)(iVar6 + DAT_00063b94) = **(undefined2 **)(iVar6 + DAT_00063b90);
  iVar3 = **(int **)(iVar6 + DAT_00063b98);
  **(undefined2 **)(iVar6 + DAT_00063b9c) = *(undefined2 *)(iVar3 + 0x92);
  **(undefined2 **)(iVar6 + DAT_00063ba0) = *(undefined2 *)(iVar3 + 0x94);
  sVar2 = 0;
  do {
    psVar4 = (short *)(iVar5 + *(int *)(iVar6 + DAT_00063ba8));
    if ((int)*psVar4 == **(char **)(iVar6 + DAT_00063ba4) + -10) {
      sVar1 = psVar4[1];
      if (sVar1 != -1) {
        sVar2 = sVar1;
      }
    }
    iVar5 = iVar5 + 0xe;
  } while (iVar5 != DAT_00063bac);
  **(short **)(iVar6 + DAT_00063bb0) = sVar2 + 1;
  return;
}

