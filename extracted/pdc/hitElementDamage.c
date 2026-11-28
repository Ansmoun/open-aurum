// hitElementDamage @ 00057664

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00057678) */
/* WARNING: Removing unreachable block (ram,0x00057678) */

int hitElementDamage(int param_1,int param_2,int param_3,int param_4,undefined1 param_5)

{
  int iVar1;
  
  iVar1 = 0;
  switch(param_5) {
  case 1:
    iVar1 = param_1 * 3;
    break;
  case 2:
    iVar1 = param_3 * 3;
    break;
  case 3:
    iVar1 = param_2 * 3;
    break;
  case 4:
    iVar1 = param_4 * 3;
  }
  return iVar1;
}

