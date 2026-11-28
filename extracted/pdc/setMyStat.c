// setMyStat @ 0006fda8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006ff94) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006ffd4) */
/* WARNING: Removing unreachable block (ram,0x0006ff94) */
/* WARNING: Removing unreachable block (ram,0x0006ffd4) */

void setMyStat(int param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  short sVar3;
  undefined1 uVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  short *psVar9;
  
  iVar8 = DAT_000700a0 + 0x6fdb4;
  iVar5 = *(int *)(iVar8 + DAT_000700a4);
  iVar6 = iVar5 + *(short *)(param_1 + 2) * 0x1a;
  *(char *)(param_1 + 0x11) = (char)*(undefined2 *)(iVar6 + 2);
  *(int *)(param_1 + 0x18) = (int)*(short *)(iVar6 + 4);
  *(int *)(param_1 + 0x14) = (int)*(short *)(iVar6 + 4) * (int)*(short *)(iVar6 + 4);
  *(undefined1 *)(param_1 + 0x96) = 0;
  *(undefined1 *)(param_1 + 0x97) = 0;
  *(undefined1 *)(param_1 + 0x98) = 0xff;
  *(undefined2 *)(param_1 + 0x92) = 0;
  *(undefined2 *)(param_1 + 0x94) = 0;
  *(undefined2 *)(param_1 + 0xa0) = 0;
  *(undefined2 *)(param_1 + 0xa2) = 0xffff;
  *(undefined2 *)(param_1 + 0xa4) = 0xffff;
  *(undefined2 *)(param_1 + 0xac) = 0;
  *(undefined2 *)(param_1 + 0xae) = 0;
  *(undefined2 *)(param_1 + 0xb4) = 0;
  *(undefined4 *)(param_1 + 0xc0) = 0;
  *(undefined4 *)(param_1 + 0xc4) = 0;
  *(undefined1 *)(param_1 + 200) = 0xff;
  initUnitAllBuffInfo();
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0xc0) = 0;
    *(undefined4 *)(param_1 + 0xc4) = 0;
    *(undefined4 *)(param_1 + 0x1c) = 0x95;
    *(undefined4 *)(param_1 + 0x20) = 0x95;
    **(undefined4 **)(iVar8 + DAT_00070170) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0x4f;
    *(undefined4 *)(param_1 + 0x28) = 0x4f;
    **(undefined4 **)(iVar8 + DAT_00070174) = 0;
    *(undefined1 *)(param_1 + 0x2c) = 1;
    *(undefined1 *)(param_1 + 0x2d) = 1;
    *(undefined1 *)(param_1 + 0x2e) = 0;
    **(undefined2 **)(iVar8 + DAT_00070178) = 0;
    **(undefined2 **)(iVar8 + DAT_0007017c) = 0;
    **(undefined2 **)(iVar8 + DAT_00070180) = 0;
    **(undefined2 **)(iVar8 + DAT_00070184) = 0;
    **(undefined2 **)(iVar8 + DAT_00070188) = 0;
    **(undefined2 **)(iVar8 + DAT_0007018c) = 0;
    **(undefined2 **)(iVar8 + DAT_00070190) = 0;
    **(undefined2 **)(iVar8 + DAT_00070194) = 0;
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
    *(undefined1 *)(param_1 + 0x82) = 0;
    *(undefined2 *)(param_1 + 100) = 0;
    *(undefined2 *)(param_1 + 0x66) = 0;
    *(undefined2 *)(param_1 + 0x68) = 0;
    *(undefined2 *)(param_1 + 0x6a) = 0;
    *(undefined1 *)(param_1 + 0x83) = 8;
    *(undefined2 *)(param_1 + 0x70) = 1;
    *(undefined2 *)(param_1 + 0x78) = 1;
    *(undefined2 *)(param_1 + 0x7a) = 1;
    *(undefined2 *)(param_1 + 0x7c) = 0;
    *(undefined2 *)(param_1 + 0x7e) = 0;
    *(undefined2 *)(param_1 + 0x80) = 0;
    *(undefined4 *)(param_1 + 0x88) = 0;
    *(undefined4 *)(param_1 + 0x8c) = 0x1e;
    *(undefined2 *)(param_1 + 0x90) = 1;
    goto switchD_0006ff94_caseD_9;
  }
  *(undefined4 *)(param_1 + 0x1c) = 10;
  *(undefined4 *)(param_1 + 0x20) = 10;
  *(undefined4 *)(param_1 + 0x24) = 10;
  *(undefined4 *)(param_1 + 0x28) = 10;
  *(undefined1 *)(param_1 + 0x2c) = 0;
  *(undefined1 *)(param_1 + 0x2d) = 0;
  *(undefined1 *)(param_1 + 0x2e) = 0;
  *(undefined4 *)(param_1 + 0x34) = 1;
  *(undefined4 *)(param_1 + 0x38) = 1;
  *(undefined4 *)(param_1 + 0x3c) = 1;
  *(undefined4 *)(param_1 + 0x40) = 1;
  *(undefined4 *)(param_1 + 0x44) = 1;
  *(undefined4 *)(param_1 + 0x48) = 1;
  *(undefined4 *)(param_1 + 0x4c) = 1;
  *(undefined4 *)(param_1 + 0x50) = 1;
  *(undefined4 *)(param_1 + 0x54) = 1;
  *(undefined4 *)(param_1 + 0x58) = 1;
  *(undefined4 *)(param_1 + 0x5c) = 1;
  *(undefined4 *)(param_1 + 0x60) = 1;
  *(undefined2 *)(param_1 + 0x70) = 1;
  *(undefined2 *)(param_1 + 0x78) = 1;
  *(undefined2 *)(param_1 + 0x7a) = 1;
  *(undefined2 *)(param_1 + 0x7c) = 1;
  *(undefined2 *)(param_1 + 0x7e) = 1;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x66) = 0;
  *(undefined2 *)(param_1 + 0x68) = 0;
  *(undefined2 *)(param_1 + 0x6a) = 0;
  *(undefined2 *)(param_1 + 0x80) = 0;
  pcVar7 = *(char **)(iVar8 + DAT_000700a8);
  iVar6 = *(int *)(iVar8 + DAT_000700ac);
  psVar9 = *(short **)(iVar8 + DAT_000700b0);
  if (*pcVar7 == '\0') {
    pcVar2 = (char *)getCashDungeonPlayStruct();
    if (*pcVar2 == '\0') {
      sVar3 = *psVar9;
    }
    else {
      sVar3 = **(short **)(iVar8 + DAT_000700b4);
    }
    uVar4 = (undefined1)*(undefined2 *)(iVar6 + sVar3 * 0x24 + 0x16);
  }
  else {
    pcVar2 = (char *)getCashDungeonPlayStruct();
    if (*pcVar2 == '\0') {
      sVar3 = *psVar9;
    }
    else {
      sVar3 = **(short **)(iVar8 + DAT_000700b4);
    }
    uVar4 = (undefined1)*(undefined2 *)(iVar6 + sVar3 * 0x24 + 0x18);
  }
  *(undefined1 *)(param_1 + 0x82) = uVar4;
  if (*(char *)(param_1 + 0x82) == '\x05') {
    *(char *)(param_1 + 0x82) = **(char **)(iVar8 + DAT_000700b8);
  }
  cVar1 = *(char *)(param_1 + 0x12);
  if ((byte)(cVar1 - 9U) < 2) {
    *(undefined1 *)(param_1 + 0x82) = 0;
  }
  *(char *)(param_1 + 0x83) = (char)*(undefined2 *)(iVar5 + *(short *)(param_1 + 2) * 0x1a + 6);
  *(undefined1 *)(param_1 + 0x84) = 1;
  *(undefined4 *)(param_1 + 0x88) = 0;
  *(undefined4 *)(param_1 + 0x8c) = 10;
  *(short *)(param_1 + 0x90) = 1;
  if (*pcVar7 == '\0') {
    sVar3 = (short)*(char *)(iVar6 + *psVar9 * 0x24 + 8);
  }
  else {
    sVar3 = *(short *)(iVar6 + *psVar9 * 0x24 + 10) + 0x46;
  }
  *(short *)(param_1 + 0x90) = sVar3;
  if (*(short *)(param_1 + 0xa6) != 1) {
    *(undefined1 *)(param_1 + 0x82) = 0;
  }
  iVar5 = (int)*(short *)(param_1 + 0x90);
  if (iVar5 == 1) {
    if (1 < (byte)(cVar1 - 9U)) {
      *(undefined4 *)(param_1 + 0x88) = 2;
    }
    goto switchD_0006ff94_caseD_9;
  }
  if ((ushort)(*(short *)(param_1 + 0x90) - 2U) < 0x1c) {
    switch(cVar1) {
    default:
      iVar6 = (iVar5 + -1) * 5;
      break;
    case '\x03':
    case '\x04':
    case '\x05':
    case '\a':
      iVar5 = iVar5 + -1;
      iVar6 = 0x14;
      goto LAB_0006ffbe;
    case '\x06':
      iVar6 = 0x32;
LAB_0006ffbe:
      iVar6 = iVar6 * iVar5;
      break;
    case '\b':
      iVar6 = (iVar5 + -1) * 4;
      break;
    case '\t':
    case '\n':
      goto switchD_0006ff94_caseD_9;
    }
    *(int *)(param_1 + 0x88) = iVar6;
    goto switchD_0006ff94_caseD_9;
  }
  switch(cVar1) {
  case '\0':
  case '\x01':
  case '\x02':
    iVar6 = __divsi3(iVar5 * iVar5 * (iVar5 + 1),3);
    iVar6 = iVar6 + 4000;
    break;
  case '\x03':
  case '\x04':
  case '\x05':
    iVar6 = __divsi3(iVar5 * iVar5 * (iVar5 + 1),3);
    goto LAB_00070042;
  case '\x06':
    iVar6 = __divsi3(iVar5 * iVar5 * (iVar5 + 1),3);
    iVar5 = __divsi3(iVar6 + 4000,iVar5 * 5 + -0x3a);
    iVar5 = iVar5 * 10;
    goto LAB_0007009c;
  case '\a':
    iVar6 = __divsi3(iVar5 * iVar5 * (iVar5 + 1),3);
LAB_00070042:
    iVar5 = __divsi3(iVar6 + 4000,iVar5 * 5 + -0x3a);
    iVar5 = iVar5 << 2;
    goto LAB_0007009c;
  case '\b':
    iVar6 = __divsi3(iVar5 * iVar5 * (iVar5 + 1),3);
    iVar6 = iVar6 + 4000;
    break;
  case '\t':
  case '\n':
    goto switchD_0006ff94_caseD_9;
  default:
    iVar6 = __divsi3(iVar5 * iVar5 * (iVar5 + 1),3);
    iVar6 = iVar6 + 4000;
  }
  iVar5 = __divsi3(iVar6,iVar5 * 5 + -0x3a);
LAB_0007009c:
  *(int *)(param_1 + 0x88) = iVar5;
switchD_0006ff94_caseD_9:
  resetMyStat(param_1);
  *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(param_1 + 0x20);
  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x28);
  return;
}

