// gatherOverlapItem @ 00075964

undefined8 gatherOverlapItem(short *param_1,short *param_2)

{
  char *pcVar1;
  void *__s;
  undefined2 *puVar2;
  short *psVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  short *psVar7;
  void *pvVar8;
  short *local_1c;
  
  local_1c = param_1;
  if (0 < (int)param_2) {
    __s = malloc((int)param_2 * 6);
    memset(__s,-1,(int)param_2 * 6);
    psVar3 = (short *)0x0;
    sVar5 = 0;
    psVar7 = param_1;
    while( true ) {
      if (psVar3 == param_2) break;
      if (*(char *)(*(int *)(DAT_00075a3c + 0x75998) + *psVar7 * 9 + 5) == '\0') {
        puVar2 = (undefined2 *)((int)__s + sVar5 * 6);
        *puVar2 = (short)psVar3;
        sVar5 = sVar5 + 1;
        puVar2[1] = *psVar7;
        puVar2[2] = psVar7[1];
      }
      psVar3 = (short *)((int)psVar3 + 1);
      psVar7 = psVar7 + 0x35;
    }
    local_1c = param_2;
    if (sVar5 != 0) {
      local_1c = (short *)((uint)(ushort)(sVar5 - 1U) * -6 + -6);
      psVar7 = (short *)0x0;
      pvVar8 = (void *)((int)__s + (short)(sVar5 - 1U) * 6);
      do {
        iVar4 = (int)pvVar8 + (int)psVar7;
        pcVar1 = (char *)((int)pvVar8 + (int)psVar7);
        psVar7 = psVar7 + -3;
        removeItemFromInvenUseIdx
                  ((int)*(short *)(iVar4 + 2),(int)*(short *)(iVar4 + 4),(int)*pcVar1);
      } while (psVar7 != local_1c);
      sVar6 = 0;
      pvVar8 = __s;
      do {
        sVar6 = sVar6 + 1;
        putItemToInven((int)*(short *)((int)pvVar8 + 2),(int)*(short *)((int)pvVar8 + 4),0);
        pvVar8 = (void *)((int)pvVar8 + 6);
      } while (sVar6 < sVar5);
    }
    MC_knlFree(__s);
  }
  return CONCAT44(local_1c,param_1);
}

