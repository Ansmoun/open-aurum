// getItemListFromData @ 0007392c

undefined8 getItemListFromData(int param_1)

{
  void *pvVar1;
  short *psVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  
  iVar4 = DAT_000739a8;
  freeTmpItemInven();
  iVar4 = iVar4 + 0x7393c;
  **(undefined1 **)(iVar4 + DAT_000739ac) = 0;
  iVar5 = DAT_000739b4;
  pcVar6 = *(char **)(iVar4 + DAT_000739b0);
  *pcVar6 = '\0';
  pcVar7 = *(char **)(iVar4 + iVar5);
  *pcVar7 = '`';
  pvVar1 = malloc(0xc0);
  **(undefined4 **)(iVar4 + DAT_000739b8) = pvVar1;
  piVar3 = *(int **)(iVar4 + DAT_000739bc);
  *piVar3 = (int)pvVar1;
  for (iVar5 = 0; (int)(short)iVar5 < (int)*pcVar7; iVar5 = iVar5 + 1) {
    *(undefined2 *)(iVar5 * 2 + *piVar3) = 0xffff;
  }
  iVar5 = 0;
  iVar4 = *(int *)(iVar4 + DAT_000739c0);
  do {
    psVar2 = (short *)(iVar5 + iVar4);
    if (*psVar2 == param_1) {
      *(short *)(*pcVar6 * 2 + *piVar3) = psVar2[1];
      *pcVar6 = *pcVar6 + '\x01';
    }
    iVar5 = iVar5 + 4;
  } while (iVar5 != 0x44);
  return CONCAT44(param_1,param_1);
}

