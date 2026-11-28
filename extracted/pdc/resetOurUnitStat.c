// resetOurUnitStat @ 0006ad1a

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006ada6) */
/* WARNING: Removing unreachable block (ram,0x0006ada6) */

void resetOurUnitStat(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_2c;
  int local_28;
  
  if (*(short *)(param_1 + 0xa6) != 0) goto LAB_0006ae94;
  *(undefined1 *)(param_1 + 0xda) = 0;
  *(undefined1 *)(param_1 + 0xdb) = 0;
  *(undefined4 *)(param_1 + 0x20) = 10;
  *(undefined4 *)(param_1 + 0x28) = 10;
  *(undefined4 *)(param_1 + 0x34) = 1;
  *(undefined4 *)(param_1 + 0x38) = 1;
  *(undefined4 *)(param_1 + 0x3c) = 1;
  *(undefined4 *)(param_1 + 0x40) = 1;
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 0x4c) = 0;
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined4 *)(param_1 + 0x54) = 0;
  *(undefined4 *)(param_1 + 0x58) = 0;
  *(undefined4 *)(param_1 + 0x5c) = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x66) = 0;
  *(undefined2 *)(param_1 + 0x68) = 0;
  *(undefined2 *)(param_1 + 0x6a) = 0;
  *(undefined2 *)(param_1 + 0x70) = 1;
  *(undefined2 *)(param_1 + 0x78) = 1;
  *(undefined2 *)(param_1 + 0x7a) = 1;
  *(undefined2 *)(param_1 + 0x7c) = 1;
  *(undefined2 *)(param_1 + 0x7e) = 0;
  *(undefined2 *)(param_1 + 0x80) = 0;
  *(short *)(param_1 + 0x90) = (short)param_2;
  switch(*(undefined1 *)(param_1 + 0x82)) {
  case 1:
    *(undefined2 *)(param_1 + 0x68) = 300;
    iVar5 = param_2;
    goto LAB_0006adde;
  case 2:
    iVar5 = 0;
    *(undefined2 *)(param_1 + 0x6a) = 300;
    local_28 = 0;
    local_2c = 0;
    iVar4 = param_2;
    break;
  case 3:
    *(undefined2 *)(param_1 + 0x66) = 300;
    iVar5 = 0;
    local_28 = 0;
    iVar4 = 0;
    local_2c = param_2;
    break;
  case 4:
    *(undefined2 *)(param_1 + 100) = 300;
    iVar5 = 0;
    local_28 = param_2;
    goto LAB_0006ade0;
  default:
    iVar5 = 0;
LAB_0006adde:
    local_28 = 0;
LAB_0006ade0:
    local_2c = 0;
    iVar4 = local_2c;
  }
  iVar2 = __divsi3(param_2 * 0x1b,10);
  sVar1 = __divsi3(param_2,10);
  iVar2 = ((iVar2 + param_2 * 3) - (int)sVar1) + 10;
  *(int *)(param_1 + 0x20) = iVar2;
  *(int *)(param_1 + 0x1c) = iVar2;
  *(int *)(param_1 + 0x28) = param_2;
  *(int *)(param_1 + 0x24) = param_2;
  iVar2 = __divsi3((param_2 + 2) * (param_2 * 0x19 + 0x32),10);
  iVar3 = __divsi3(param_2 * 3,0x28);
  iVar3 = __divsi3(iVar2 + 100,iVar3 + 5);
  iVar2 = __divsi3((param_2 + 2) * (param_2 * 0x12 + 0x24),10);
  iVar2 = __divsi3(iVar2 + 100,0x28);
  iVar3 = iVar3 + iVar2;
  *(int *)(param_1 + 0x40) = iVar3;
  *(int *)(param_1 + 0x38) = iVar3;
  iVar2 = (iVar3 - param_2) + -3;
  *(int *)(param_1 + 0x3c) = iVar2;
  *(int *)(param_1 + 0x34) = iVar2;
  *(undefined2 *)(param_1 + 0x70) = 0;
  *(undefined2 *)(param_1 + 0x78) = 0x50;
  *(undefined2 *)(param_1 + 0x7c) = 5;
  *(undefined2 *)(param_1 + 0x7e) = 100;
  iVar2 = __divsi3();
  *(int *)(param_1 + 0x48) = iVar2 * local_2c;
  *(int *)(param_1 + 0x4c) = iVar2 * iVar5;
  *(int *)(param_1 + 0x44) = iVar2 * local_28;
  *(int *)(param_1 + 0x50) = iVar2 * iVar4;
LAB_0006ae94:
  if (*(int *)(param_1 + 0x20) < *(int *)(param_1 + 0x1c)) {
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x20);
  }
  if (*(int *)(param_1 + 0x28) < *(int *)(param_1 + 0x24)) {
    *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x28);
  }
  return;
}

