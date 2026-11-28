// checkFullStashInven @ 00075644

int checkFullStashInven(int param_1,undefined4 param_2)

{
  short sVar1;
  char cVar2;
  int iVar3;
  uint extraout_r1;
  char *pcVar4;
  char *pcVar5;
  short *psVar6;
  uint uVar7;
  int iVar8;
  
  iVar8 = DAT_000756f0 + 0x75650;
  pcVar4 = *(char **)(iVar8 + DAT_000756f8);
  pcVar5 = *(char **)(iVar8 + DAT_000756fc);
  if (*(char *)(*(int *)(iVar8 + DAT_000756f4) + param_1 * 9 + 5) == '\0') {
    psVar6 = *(short **)(iVar8 + DAT_00075700);
    sVar1 = *psVar6;
    iVar3 = searchItemFromInven();
    if (iVar3 != 0) {
      getItemTotalCount(*(undefined4 *)(iVar8 + DAT_00075704),(int)*pcVar4,param_1);
      sVar1 = *psVar6;
    }
    cVar2 = __divsi3(param_2,(int)sVar1);
    __aeabi_idivmod(param_2,(int)sVar1);
    if ((extraout_r1 & 0xff) != 0) {
      cVar2 = cVar2 + '\x01';
    }
    iVar8 = 3;
    if ((int)*pcVar4 + (int)cVar2 <= (int)*pcVar5) {
      iVar8 = 2;
    }
  }
  else {
    uVar7 = (uint)*pcVar5;
    iVar8 = (((int)*pcVar4 >> 0x1f) - ((int)uVar7 >> 0x1f)) + (uint)(uVar7 <= (uint)(int)*pcVar4) +
            2;
  }
  return iVar8;
}

