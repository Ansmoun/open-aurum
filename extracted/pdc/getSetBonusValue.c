// getSetBonusValue @ 00072654

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0007267a) */
/* WARNING: Removing unreachable block (ram,0x0007267a) */

int getSetBonusValue(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  
  iVar2 = 0;
  if (-1 < param_1) {
    iVar2 = *(int *)(DAT_000726e8 + 0x72664) + param_1 * 8;
    sVar1 = *(short *)(iVar2 + 4);
    if ((sVar1 == 0x1d) || (param_2 < 100)) {
      iVar2 = (int)*(short *)(*(int *)(DAT_000726e8 + 0x72664) + param_1 * 8 + 6);
    }
    else {
      iVar2 = (int)*(short *)(iVar2 + 6);
      switch(sVar1) {
      case 0:
        iVar2 = iVar2 + 1000;
        break;
      case 1:
        iVar2 = iVar2 + 500;
        break;
      case 4:
        iVar2 = iVar2 + 0x2b;
        break;
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xc:
        iVar2 = iVar2 + 0x96;
        break;
      case 0xd:
        iVar2 = iVar2 + 8;
        break;
      case 0xe:
      case 0x11:
        iVar2 = iVar2 + 0x1e;
        break;
      case 0xf:
      case 0x21:
        iVar2 = iVar2 + 100;
        break;
      case 0x10:
        iVar2 = iVar2 + 0x37;
        break;
      case 0x14:
        iVar2 = iVar2 + 0x50;
        break;
      case 0x16:
        iVar2 = iVar2 + 0x13;
        break;
      case 0x17:
      case 0x1b:
        iVar2 = iVar2 + 0x32;
        break;
      case 0x19:
        iVar2 = iVar2 + 0xf;
        break;
      case 0x1a:
        iVar2 = iVar2 + 0x14;
        break;
      case 0x1c:
        iVar2 = iVar2 + 0xc;
      }
    }
  }
  return iVar2;
}

