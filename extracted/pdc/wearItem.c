// wearItem @ 0006fa70

void wearItem(undefined4 param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  void *__src;
  short local_88 [54];
  int local_1c;
  
  iVar8 = DAT_0006fc88 + 0x6fa80;
  piVar4 = *(int **)(iVar8 + DAT_0006fc8c);
  local_1c = *piVar4;
  uVar7 = 0;
  iVar6 = *(int *)(iVar8 + DAT_0006fc90);
  sVar1 = *(short *)(param_2 * 0x6a + iVar6);
  if (param_3 < 0) goto LAB_0006fc72;
  memset(local_88,0,0x6a);
  local_88[0] = -1;
  if (param_3 == 3) {
    iVar9 = *(int *)(iVar8 + DAT_0006fc98);
    iVar5 = (int)sVar1;
    if (**(char **)(iVar8 + DAT_0006fc94) == '\0') {
      if (((-1 < iVar5) &&
          (iVar3 = getItemWeaponStyle((int)*(char *)(iVar9 + iVar5 * 9)), iVar3 == 1)) &&
         (-1 < *(short *)(*(int *)(iVar8 + DAT_0006fc9c) + 0x1a8))) {
LAB_0006fb74:
        iVar3 = stripItemInven(param_1,4);
        if (iVar3 == 0) {
          uVar7 = 0;
          goto LAB_0006fc72;
        }
      }
    }
    else if ((**(char **)(iVar8 + DAT_0006fc94) == '\x01') &&
            (iVar3 = (int)*(short *)(*(int *)(iVar8 + DAT_0006fc9c) + 0x1a8), -1 < iVar3)) {
      iVar2 = iVar5;
      if ('\0' < *(char *)(*(int *)(iVar8 + DAT_0006fca0) + 0x44)) {
        iVar2 = getItemWeaponStyle((int)*(char *)(iVar9 + iVar5 * 9));
        if (iVar2 != 0) {
          if (((iVar2 == 1) &&
              (iVar3 = getItemWeaponStyle((int)*(char *)(iVar9 + iVar3 * 9)), iVar3 == 3)) &&
             (iVar3 = stripItemInven(param_1,4), iVar3 == 0)) goto LAB_0006fc72;
          goto LAB_0006fb82;
        }
        iVar2 = iVar3;
      }
      iVar3 = getItemWeaponStyle((int)*(char *)(iVar9 + iVar2 * 9));
      if (iVar3 == 1) goto LAB_0006fb74;
    }
LAB_0006fb82:
    if (*(char *)(iVar9 + iVar5 * 9) == '\a') {
      uVar7 = 4;
LAB_0006fbea:
      iVar9 = stripItemInven(param_1,uVar7);
      uVar7 = 0;
      if (iVar9 == 0) goto LAB_0006fc72;
    }
  }
  else if ((param_3 == 4) &&
          (iVar9 = (int)*(short *)(*(int *)(iVar8 + DAT_0006fc9c) + 0x13e), -1 < iVar9)) {
    iVar5 = *(int *)(iVar8 + DAT_0006fc98);
    if (*(char *)(iVar9 * 9 + iVar5) == '\a') {
      iVar3 = stripItemInven(param_1,3);
      uVar7 = 0;
      if (iVar3 == 0) goto LAB_0006fc72;
    }
    iVar3 = getItemWeaponStyle((int)*(char *)(iVar5 + sVar1 * 9));
    if ((iVar3 == 3) && (iVar9 = getItemWeaponStyle((int)*(char *)(iVar5 + iVar9 * 9)), iVar9 == 1))
    {
      uVar7 = 3;
      goto LAB_0006fbea;
    }
  }
  iVar8 = *(int *)(iVar8 + DAT_0006fc9c);
  if (-1 < *(short *)(param_3 * 0x6a + iVar8)) {
    memset(local_88,0,0x6a);
    memcpy(local_88,(void *)(iVar8 + param_3 * 0x6a),0x6a);
  }
  stripItem(param_1,param_3);
  __src = (void *)(iVar6 + param_2 * 0x6a);
  memcpy((void *)(iVar8 + param_3 * 0x6a),__src,0x6a);
  if (local_88[0] < 0) {
    removeCopyItem((int)*(short *)(iVar6 + param_2 * 0x6a),param_2);
  }
  else {
    memcpy(__src,local_88,0x6a);
  }
  wearItemWithData(param_1,iVar8 + param_3 * 0x6a,param_3);
  uVar7 = 1;
LAB_0006fc72:
  if (local_1c != *piVar4) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar7);
  }
  return;
}

