// getEquipPosX @ 00040e90

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00040e9c) */
/* WARNING: Removing unreachable block (ram,0x00040e9c) */

int getEquipPosX(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = 0;
  switch(param_3) {
  case 0:
  case 1:
    iVar1 = param_1 + (param_2 >> 1);
    break;
  case 2:
    iVar1 = param_1 + -7;
    break;
  case 3:
    iVar1 = param_1 + param_2 + 7;
  }
  return iVar1;
}

