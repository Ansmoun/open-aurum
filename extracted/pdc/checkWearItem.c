// checkWearItem @ 0003b888

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING: Function: __gnu_thumb1_case_sqi replaced with injection: switchS8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003b9a2) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003ba10) */
/* WARNING: Removing unreachable block (ram,0x0003b9a2) */
/* WARNING: Removing unreachable block (ram,0x0003ba10) */

undefined4 checkWearItem(short *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  
  iVar7 = (int)*param_1;
  iVar5 = DAT_0003ba18 + 0x3b89c;
  if (iVar7 < 0) {
    return 0;
  }
  iVar2 = getWeaponItemType(iVar7);
  if (iVar2 == 0) {
    cVar1 = **(char **)(iVar5 + DAT_0003ba1c);
    uVar3 = (uint)*(byte *)(*(int *)(iVar5 + DAT_0003ba20) + iVar7 * 9);
    if (cVar1 == '\x02') {
      if (1 < uVar3 - 7) {
        iVar5 = DAT_0003ba24 + 0x3b8d2;
        goto LAB_0003b8e0;
      }
      goto LAB_0003b958;
    }
    if (uVar3 - 7 < 2) {
      iVar5 = DAT_0003ba28 + 0x3b8e2;
LAB_0003b8e0:
      setPopupInfo(0,0xffffffff,iVar5,DAT_0003ba2c,0xffffffff,1);
      return 0;
    }
    if (param_2 != 4) goto LAB_0003b958;
    if (cVar1 == '\0') {
      if ((('\0' < *(char *)(*(int *)(iVar5 + DAT_0003ba30) + 0x42)) &&
          (-1 < *(short *)(*(int *)(iVar5 + DAT_0003ba34) + 0x13e))) && (uVar3 - 4 < 3)) {
        iVar5 = DAT_0003ba38 + 0x3b928;
        goto LAB_0003b8e0;
      }
      goto LAB_0003b958;
    }
    if (((cVar1 != '\x01') || (*(char *)(*(int *)(iVar5 + DAT_0003ba30) + 0x44) < '\x01')) ||
       ((*(short *)(*(int *)(iVar5 + DAT_0003ba34) + 0x13e) < 0 || (3 < uVar3)))) goto LAB_0003b958;
    iVar5 = DAT_0003ba3c + 0x3b958;
  }
  else {
LAB_0003b958:
    if ((0 < param_1[8]) && (*(short *)(**(int **)(iVar5 + DAT_0003ba40) + 0x90) < param_1[8])) {
      iVar5 = DAT_0003ba44 + 0x3b97a;
      goto LAB_0003b9ee;
    }
    if (*(char *)(*(int *)(iVar5 + DAT_0003ba48) +
                 (int)*(char *)(iVar7 * 9 + *(int *)(iVar5 + DAT_0003ba20))) == '\0') {
      return 1;
    }
    sVar6 = 0;
    iVar2 = *(int *)(iVar5 + DAT_0003ba4c);
    switch(*(undefined2 *)(iVar7 * 0x1a + iVar2)) {
    case 0x19:
      iVar4 = DAT_0003ba50;
      break;
    case 0x1a:
      iVar4 = DAT_0003ba54;
      break;
    case 0x1b:
      iVar4 = DAT_0003ba58;
      break;
    case 0x1c:
      iVar4 = DAT_0003ba5c;
      break;
    default:
      goto switchD_0003b9a2_default;
    }
    sVar6 = **(short **)(iVar5 + iVar4);
switchD_0003b9a2_default:
    iVar5 = equiplimitvalue(iVar7);
    if (iVar5 <= sVar6) {
      return 1;
    }
    switch(*(undefined2 *)(iVar2 + iVar7 * 0x1a)) {
    case 0x19:
      iVar5 = DAT_0003ba60 + 0x3b9de;
      break;
    case 0x1a:
      iVar5 = DAT_0003ba64 + 0x3b9e4;
      break;
    case 0x1b:
      iVar5 = DAT_0003ba68 + 0x3b9ea;
      break;
    case 0x1c:
      iVar5 = DAT_0003ba6c + 0x3b9f0;
      break;
    default:
      goto switchD_0003ba10_default;
    }
  }
LAB_0003b9ee:
  setPopupInfo(0,0xffffffff,iVar5,DAT_0003ba2c,0xffffffff,1);
switchD_0003ba10_default:
  return 0;
}

