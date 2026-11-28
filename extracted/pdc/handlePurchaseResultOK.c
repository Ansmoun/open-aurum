// handlePurchaseResultOK @ 00033288

void handlePurchaseResultOK(char *param_1,uint param_2)

{
  int iVar1;
  char *__s2;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 local_30 [4];
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  puVar3 = local_30;
  local_30[0] = *(undefined4 *)(DAT_000332e8 + 0x33294);
  local_30[1] = *(undefined4 *)(DAT_000332e8 + 0x33298);
  local_30[2] = *(undefined4 *)(DAT_000332e8 + 0x3329c);
  local_30[3] = *(undefined4 *)(DAT_000332e8 + 0x332a0);
  uStack_20 = *(undefined4 *)(DAT_000332e8 + 0x332a4);
  uStack_1c = *(undefined4 *)(DAT_000332e8 + 0x332a8);
  if (((int)param_2 < 0) && (param_2 = 0, param_1 != (char *)0x0)) {
    param_2 = 0;
    do {
      __s2 = (char *)*puVar3;
      puVar3 = puVar3 + 1;
      iVar1 = strcmp(param_1,__s2);
      if (iVar1 == 0) goto LAB_000332c4;
      param_2 = param_2 + 1 & 0xff;
    } while (param_2 != 6);
    param_2 = 0;
  }
LAB_000332c4:
  iVar1 = *(int *)(param_2 * 4 + *(int *)(DAT_000332ec + 0x332cc));
  piVar2 = *(int **)(DAT_000332f0 + 0x332d4);
  if (0 < iVar1) {
    *piVar2 = *piVar2 + iVar1;
  }
  saveGemData(*piVar2);
  return;
}

