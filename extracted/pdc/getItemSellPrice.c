// getItemSellPrice @ 00073b4c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00073b78) */
/* WARNING: Removing unreachable block (ram,0x00073b78) */

int getItemSellPrice(short *param_1)

{
  int iVar1;
  
  iVar1 = checkEquipItem((int)*(char *)(*param_1 * 9 + *(int *)(DAT_00073ba8 + 0x73b5a)));
  if (iVar1 == 0) {
    iVar1 = __divsi3(*(undefined4 *)(*param_1 * 4 + *(int *)(DAT_00073bac + 0x73b9c)),10);
  }
  else {
    iVar1 = 0;
    if (*(byte *)(param_1 + 9) < 5) {
      switch(*(byte *)(param_1 + 9)) {
      case 0:
        iVar1 = 10;
        break;
      case 1:
        iVar1 = 0x14;
        break;
      default:
        iVar1 = 0x32;
      }
      iVar1 = param_1[8] * iVar1;
    }
  }
  return iVar1;
}

