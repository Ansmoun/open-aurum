// setPackageItemInfo @ 000766ec

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00076702) */
/* WARNING: Removing unreachable block (ram,0x00076702) */

void setPackageItemInfo(int param_1,uint param_2,undefined2 param_3,undefined2 param_4)

{
  if (param_2 < 5) {
    switch(param_2) {
    case 1:
      *(undefined2 *)(param_1 + 8) = param_3;
      *(undefined2 *)(param_1 + 0x20) = param_4;
      break;
    case 2:
      *(undefined2 *)(param_1 + 10) = param_3;
      *(undefined2 *)(param_1 + 0x22) = param_4;
      break;
    case 3:
      *(undefined2 *)(param_1 + 0x14) = param_3;
      *(undefined2 *)(param_1 + 0x24) = param_4;
      break;
    case 4:
      *(undefined2 *)(param_1 + 0x16) = param_3;
      *(undefined2 *)(param_1 + 0x26) = param_4;
      break;
    default:
      *(undefined2 *)(param_1 + 6) = param_3;
      *(undefined2 *)(param_1 + 0x1e) = param_4;
    }
  }
  return;
}

