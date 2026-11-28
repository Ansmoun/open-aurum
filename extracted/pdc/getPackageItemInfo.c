// getPackageItemInfo @ 00076794

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000767a2) */
/* WARNING: Removing unreachable block (ram,0x000767a2) */

void getPackageItemInfo(int param_1,uint param_2,undefined2 *param_3,undefined2 *param_4)

{
  undefined2 uVar1;
  
  if (param_2 < 5) {
    switch(param_2) {
    case 1:
      *param_3 = *(undefined2 *)(param_1 + 8);
      uVar1 = *(undefined2 *)(param_1 + 0x20);
      break;
    case 2:
      *param_3 = *(undefined2 *)(param_1 + 10);
      uVar1 = *(undefined2 *)(param_1 + 0x22);
      break;
    case 3:
      *param_3 = *(undefined2 *)(param_1 + 0x14);
      uVar1 = *(undefined2 *)(param_1 + 0x24);
      break;
    case 4:
      *param_3 = *(undefined2 *)(param_1 + 0x16);
      uVar1 = *(undefined2 *)(param_1 + 0x26);
      break;
    default:
      *param_3 = *(undefined2 *)(param_1 + 6);
      uVar1 = *(undefined2 *)(param_1 + 0x1e);
    }
    *param_4 = uVar1;
  }
  return;
}

