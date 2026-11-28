// GRP_SetAlign @ 0007ccaa

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007ccb6) */
/* WARNING: Removing unreachable block (ram,0x0007ccb6) */

void GRP_SetAlign(int *param_1,int *param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  
  if (param_5 - 1U < 8) {
    iVar1 = param_3 >> 1;
    switch(param_5) {
    case 1:
      param_3 = iVar1;
    case 2:
      *param_1 = *param_1 - param_3;
      return;
    case 4:
      param_3 = iVar1;
    case 5:
      *param_1 = *param_1 - param_3;
    case 3:
      param_4 = param_4 >> 1;
      break;
    case 7:
      param_3 = iVar1;
    case 8:
      *param_1 = *param_1 - param_3;
    }
    *param_2 = *param_2 - param_4;
  }
  return;
}

