// checkWearItemInven @ 000381a0

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003828a) */
/* WARNING: Removing unreachable block (ram,0x0003828a) */

undefined8 checkWearItemInven(short *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = (int)*param_1;
  uVar6 = 1;
  iVar7 = DAT_000382c8 + 0x381b2;
  if ((iVar8 < 0) || (iVar2 = getWeaponItemType(iVar8), iVar2 == -1)) goto LAB_000382c4;
  iVar2 = getWeaponItemType(iVar8);
  if (iVar2 == 0) {
    cVar1 = **(char **)(iVar7 + DAT_000382cc);
    uVar3 = (uint)*(byte *)(*(int *)(iVar7 + DAT_000382d0) + iVar8 * 9);
    uVar6 = 0;
    if (cVar1 == '\x02') {
      if (1 < uVar3 - 7) goto LAB_000382c4;
    }
    else {
      if (uVar3 - 7 < 2) goto LAB_000382c4;
      if (param_2 == 4) {
        if (cVar1 == '\0') {
          if ((('\0' < *(char *)(*(int *)(iVar7 + DAT_000382d4) + 0x42)) &&
              (-1 < *(short *)(*(int *)(iVar7 + DAT_000382d8) + 0x13e))) && (uVar3 - 4 < 3)) {
LAB_000382c2:
            uVar6 = 0;
            goto LAB_000382c4;
          }
        }
        else if ((((cVar1 == '\x01') && ('\0' < *(char *)(*(int *)(iVar7 + DAT_000382d4) + 0x44)))
                 && (-1 < *(short *)(*(int *)(iVar7 + DAT_000382d8) + 0x13e))) && (uVar3 < 4))
        goto LAB_000382c2;
      }
    }
  }
  if (((0 < param_1[8]) &&
      (uVar6 = 0, *(short *)(**(int **)(iVar7 + DAT_000382dc) + 0x90) < param_1[8])) ||
     (uVar6 = 1,
     *(char *)(*(int *)(iVar7 + DAT_000382e0) +
              (int)*(char *)(iVar8 * 9 + *(int *)(iVar7 + DAT_000382d0))) == '\0'))
  goto LAB_000382c4;
  sVar5 = 0;
  iVar2 = *(int *)(iVar7 + DAT_000382e4);
  switch(*(undefined2 *)(iVar8 * 0x1a + iVar2)) {
  case 0x19:
    iVar4 = DAT_000382e8;
    break;
  case 0x1a:
    iVar4 = DAT_000382ec;
    break;
  case 0x1b:
    iVar4 = DAT_000382f0;
    break;
  case 0x1c:
    iVar4 = DAT_000382f4;
    break;
  default:
    goto switchD_0003828a_default;
  }
  sVar5 = **(short **)(iVar7 + iVar4);
switchD_0003828a_default:
  iVar7 = equiplimitvalue(iVar8);
  uVar6 = 1;
  if (sVar5 < iVar7) {
    uVar6 = (uint)(*(short *)(iVar2 + iVar8 * 0x1a) == -1);
  }
LAB_000382c4:
  return CONCAT44(param_1,uVar6);
}

