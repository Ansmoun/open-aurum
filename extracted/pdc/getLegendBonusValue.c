// getLegendBonusValue @ 000726ec

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000726fa) */
/* WARNING: Removing unreachable block (ram,0x000726fa) */

int getLegendBonusValue(int param_1,int param_2,undefined4 param_3)

{
  if (99 < param_2) {
    switch(param_3) {
    case 0:
      param_1 = param_1 + 200;
      break;
    case 1:
      param_1 = param_1 + 300;
      break;
    case 2:
      param_1 = param_1 + 0x28;
      break;
    case 3:
      param_1 = param_1 + 0x3c;
      break;
    case 4:
    case 0xe:
    case 0x12:
    case 0x13:
    case 0x1c:
      param_1 = param_1 + 10;
      break;
    case 5:
    case 6:
    case 7:
    case 8:
      param_1 = param_1 + 0x23;
      break;
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0x10:
      param_1 = param_1 + 0x1e;
      break;
    case 0xd:
      param_1 = param_1 + 8;
      break;
    default:
      break;
    case 0x11:
      param_1 = param_1 + 5;
      break;
    case 0x14:
      param_1 = param_1 + 0x48;
      break;
    case 0x15:
      param_1 = param_1 + 100;
      break;
    case 0x16:
      param_1 = param_1 + 0xb;
      break;
    case 0x17:
    case 0x19:
      param_1 = param_1 + 0x14;
      break;
    case 0x1a:
      param_1 = param_1 + 0xc;
      break;
    case 0x1b:
      param_1 = param_1 + 0xf;
      break;
    case 0x1e:
    case 0x21:
      param_1 = param_1 + 0x62;
    }
  }
  return param_1;
}

