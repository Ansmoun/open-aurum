// handleReadData1 @ 0007b6bc

void handleReadData1(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  char *__dest;
  undefined4 local_a0;
  char acStack_9c [128];
  int local_1c;
  
  piVar8 = *(int **)(DAT_0007b7c4 + 0x7b6c6);
  local_1c = *piVar8;
  iVar1 = getNetworkP();
  uVar2 = 0;
  local_a0 = 0;
  if (DAT_0007b7cc < *(int *)(iVar1 + DAT_0007b7c8)) {
    iVar9 = iVar1 + 0x418;
    iVar3 = byteToInt(iVar9,&local_a0);
    iVar4 = byteToInt(iVar9,&local_a0);
    byteToInt(iVar9,&local_a0);
    iVar5 = byteToInt(iVar9,&local_a0);
    uVar2 = byteToInt(iVar9,&local_a0);
    if ((*(int *)(iVar1 + 8) == iVar3) && (*(int *)(iVar1 + 0xc) == iVar4)) {
      uVar2 = 1;
      if (*(int *)(iVar1 + 0x10) == iVar5) goto LAB_0007b7b2;
    }
    *(undefined4 *)(iVar1 + DAT_0007b7d0) = 0x14;
    if (iVar3 == 0) {
      iVar9 = getStartDataP(uVar2);
      if (iVar4 == 6) {
        iVar6 = NET_ReadIntInfo();
        uVar2 = NET_ReadIntInfo();
        memset(acStack_9c,0,0x80);
        NET_ReadStirngInfo(acStack_9c,0,uVar2);
        iVar7 = netCloseSocket(0);
        uVar2 = 0;
        if (iVar7 == 0) goto LAB_0007b7b2;
        __dest = (char *)(iVar9 + 2);
        *(bool *)(iVar9 + 1) = iVar6 == 1;
        memset(__dest,0,0x80);
        strcpy(__dest,acStack_9c);
        if (*(char *)(iVar9 + 1) != '\0') {
          callWebView(0,__dest);
        }
      }
    }
    uVar2 = 0;
    if (0x13 < *(int *)(iVar1 + DAT_0007b7d0)) {
      *(int *)(iVar1 + 8) = iVar3;
      *(int *)(iVar1 + 0xc) = iVar4;
      *(int *)(iVar1 + 0x10) = iVar5;
      uVar2 = 1;
    }
  }
LAB_0007b7b2:
  if (local_1c != *piVar8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar2);
  }
  return;
}

