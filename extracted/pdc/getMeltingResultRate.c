// getMeltingResultRate @ 00075bf8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00075c28) */
/* WARNING: Removing unreachable block (ram,0x00075c28) */

int getMeltingResultRate(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  short sVar5;
  uint uVar6;
  
  iVar3 = (int)*(short *)(**(char **)(DAT_00075cd8 + 0x75c04) * 0x6a +
                         *(int *)(DAT_00075cdc + 0x75c08));
  uVar6 = 0;
  uVar4 = (uint)*(byte *)(iVar3 * 9 + *(int *)(DAT_00075ce4 + 0x75c1e));
  switch(param_1 + DAT_00075ce0) {
  case 0:
    uVar6 = 3;
    if (0xd < uVar4) goto switchD_00075c28_default;
    iVar2 = DAT_00075ce8 + 0x75c8a;
    break;
  case 1:
    if (uVar4 < 0xe) {
      uVar6 = 0x19;
      if ((1 << uVar4 & DAT_00075cec) != 0) goto switchD_00075c28_default;
      uVar6 = 10;
      uVar1 = DAT_00075cf0;
LAB_00075c8c:
      if ((1 << uVar4 & uVar1) != 0) goto switchD_00075c28_default;
    }
    goto LAB_00075c90;
  case 2:
    uVar6 = 0xf;
    goto switchD_00075c28_default;
  case 3:
    uVar6 = 3;
    if (0x10 < uVar4) goto switchD_00075c28_default;
    iVar2 = DAT_00075cf4 + 0x75cc6;
    break;
  case 4:
    if (uVar4 < 0x11) {
      uVar6 = 0xf;
      if ((1 << uVar4 & DAT_00075cf8) != 0) goto switchD_00075c28_default;
      uVar6 = 5;
      uVar1 = DAT_00075cfc;
      goto LAB_00075c8c;
    }
LAB_00075c90:
    uVar6 = 3;
    goto switchD_00075c28_default;
  case 5:
    uVar6 = 3;
    if (0x10 < uVar4) goto switchD_00075c28_default;
    iVar2 = DAT_00075d00 + 0x75d0b;
    break;
  default:
    goto switchD_00075c28_default;
  }
  uVar6 = (int)*(char *)(iVar2 + uVar4) & 0xffff;
switchD_00075c28_default:
  iVar3 = *(int *)(DAT_00075ce4 + 0x75c1e) + iVar3 * 9;
  iVar3 = *(char *)(iVar3 + 2) * 2 + *(char *)(iVar3 + 1) * 10 + uVar6;
  sVar5 = (short)iVar3;
  if (100 < iVar3 * 0x10000 >> 0x10) {
    sVar5 = 100;
  }
  return (int)sVar5;
}

