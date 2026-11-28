// getElementDamageType @ 00057698

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000576ac) */
/* WARNING: Removing unreachable block (ram,0x000576ac) */

uint getElementDamageType(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  uint uVar1;
  
  uVar1 = 0;
  switch(param_5) {
  case 1:
    uVar1 = (param_1 >> 0x1f) - param_1 >> 0x1f & 3;
    break;
  case 2:
    uVar1 = (uint)((param_3 >> 0x1f) - param_3) >> 0x1f;
    break;
  case 3:
    uVar1 = ((uint)((param_2 >> 0x1f) - param_2) >> 0x1f) << 2;
    break;
  case 4:
    uVar1 = ((uint)((param_4 >> 0x1f) - param_4) >> 0x1f) << 1;
  }
  return uVar1;
}

