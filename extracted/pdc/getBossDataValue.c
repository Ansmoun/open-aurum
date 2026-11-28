// getBossDataValue @ 0006becc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006bee6) */
/* WARNING: Removing unreachable block (ram,0x0006bee6) */

int getBossDataValue(int param_1,int param_2)

{
  int iVar1;
  
  if ((param_2 < 0) || (5 < (int)*(short *)(param_1 + 2) - 0x6fU)) {
    iVar1 = -1;
  }
  else {
    switch(*(short *)(param_1 + 2)) {
    case 0x6f:
      iVar1 = DAT_0006bf24;
      break;
    case 0x70:
      iVar1 = DAT_0006bf28;
      break;
    case 0x71:
      iVar1 = DAT_0006bf2c;
      break;
    case 0x72:
      iVar1 = DAT_0006bf30;
      break;
    case 0x73:
      iVar1 = DAT_0006bf38;
      break;
    case 0x74:
      iVar1 = DAT_0006bf34;
    }
    iVar1 = (int)*(char *)(**(char **)(DAT_0006bf1c + 0x6bed4 + DAT_0006bf20) * 0x13 + param_2 +
                          *(int *)(DAT_0006bf1c + 0x6bed4 + iVar1));
  }
  return iVar1;
}

