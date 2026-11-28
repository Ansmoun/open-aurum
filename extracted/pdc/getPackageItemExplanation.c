// getPackageItemExplanation @ 00076808

void getPackageItemExplanation(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  char *pcVar5;
  short local_60;
  short local_5e;
  char acStack_5c [64];
  int local_1c;
  
  iVar2 = DAT_000768d0 + 0x76816;
  piVar4 = *(int **)(iVar2 + DAT_000768d4);
  iVar3 = 0;
  local_1c = *piVar4;
  local_60 = 0;
  local_5e = 0;
  memset(acStack_5c,0,0x40);
  pcVar5 = (char *)(DAT_000768d8 + 0x76834);
  do {
    while( true ) {
      getPackageItemInfo(param_1,iVar3,&local_60,&local_5e);
      if (iVar3 != 0) break;
      iVar3 = 1;
      pcVar1 = (char *)getLocalizedString(local_60 * 0x2d + *(int *)(iVar2 + DAT_000768dc));
      sprintf(*(char **)(iVar2 + DAT_000768e0),pcVar5,pcVar1,(int)local_5e);
    }
    if (-1 < local_60) {
      pcVar1 = (char *)getLocalizedString(local_60 * 0x2d + *(int *)(iVar2 + DAT_000768dc));
      sprintf(acStack_5c,(char *)(DAT_000768e4 + 0x76892),pcVar1,(int)local_5e);
      strcat(*(char **)(iVar2 + DAT_000768e0),acStack_5c);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 != 5);
  pcVar5 = (char *)getLocalizedString(DAT_000768e8 + 0x768ac);
  pcVar1 = *(char **)(iVar2 + DAT_000768e0);
  strcat(pcVar1,pcVar5);
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(pcVar1);
  }
  return;
}

