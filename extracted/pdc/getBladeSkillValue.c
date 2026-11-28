// getBladeSkillValue @ 000684cc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000684ee) */
/* WARNING: Removing unreachable block (ram,0x000684ee) */

int getBladeSkillValue(int param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = getBladeDataValue(param_1,2);
  sVar2 = 0;
  switch(*(undefined2 *)(*(int *)(DAT_00068514 + 0x684e0) + param_1 * 10 + 8)) {
  case 0:
    sVar2 = sVar1 * 2 + 5;
    break;
  case 1:
    sVar1 = sVar1 + 1;
  case 2:
  case 5:
    sVar2 = sVar1 * 5;
    break;
  case 3:
  case 4:
    sVar2 = sVar1 * 10;
  }
  return (int)sVar2;
}

