// successConnectNetwork @ 0003113c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00031158) */
/* WARNING: Removing unreachable block (ram,0x00031158) */

void successConnectNetwork(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = getNetworkStruct();
  *(undefined1 *)(iVar1 + 1) = 2;
  setNetDelayTime();
  setNetNoTouchTime();
  switch(*(undefined1 *)(iVar1 + 2)) {
  case 0:
    uVar2 = 1;
    break;
  case 1:
    uVar2 = 5;
    break;
  case 2:
    uVar2 = 6;
    break;
  case 3:
    uVar2 = 8;
    break;
  case 4:
    uVar2 = 10;
    break;
  case 5:
    uVar2 = 0xb;
    break;
  case 6:
    uVar2 = 0xd;
    break;
  case 7:
    uVar2 = 0xf;
    break;
  default:
    goto switchD_00031158_default;
  }
  makeDataPacket(uVar2,0);
switchD_00031158_default:
  return;
}

