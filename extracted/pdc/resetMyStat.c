// resetMyStat @ 0006d174

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006d420) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006dc44) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006df8a) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006e5a6) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006e818) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006e2de) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006d364) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006d328) */
/* WARNING: Removing unreachable block (ram,0x0006d420) */
/* WARNING: Removing unreachable block (ram,0x0006dc44) */
/* WARNING: Removing unreachable block (ram,0x0006df8a) */
/* WARNING: Removing unreachable block (ram,0x0006e5a6) */
/* WARNING: Removing unreachable block (ram,0x0006e818) */
/* WARNING: Removing unreachable block (ram,0x0006e2de) */
/* WARNING: Removing unreachable block (ram,0x0006d364) */
/* WARNING: Removing unreachable block (ram,0x0006d328) */
/* WARNING: Removing unreachable block (ram,0x0006e32c) */
/* WARNING: Removing unreachable block (ram,0x0006e350) */
/* WARNING: Removing unreachable block (ram,0x0006e390) */
/* WARNING: Removing unreachable block (ram,0x0006e3b4) */
/* WARNING: Removing unreachable block (ram,0x0006e3d8) */
/* WARNING: Removing unreachable block (ram,0x0006e3fc) */
/* WARNING: Removing unreachable block (ram,0x0006dc90) */
/* WARNING: Removing unreachable block (ram,0x0006dcb6) */
/* WARNING: Removing unreachable block (ram,0x0006dd10) */
/* WARNING: Removing unreachable block (ram,0x0006dd36) */
/* WARNING: Removing unreachable block (ram,0x0006dd5c) */
/* WARNING: Removing unreachable block (ram,0x0006dd82) */
/* WARNING: Removing unreachable block (ram,0x0006dd96) */
/* WARNING: Removing unreachable block (ram,0x0006dd70) */
/* WARNING: Removing unreachable block (ram,0x0006dd4a) */
/* WARNING: Removing unreachable block (ram,0x0006dd24) */
/* WARNING: Removing unreachable block (ram,0x0006dcca) */
/* WARNING: Removing unreachable block (ram,0x0006dca4) */
/* WARNING: Removing unreachable block (ram,0x0006e170) */
/* WARNING: Removing unreachable block (ram,0x0006e40e) */
/* WARNING: Removing unreachable block (ram,0x0006e3ea) */
/* WARNING: Removing unreachable block (ram,0x0006e3c6) */
/* WARNING: Removing unreachable block (ram,0x0006e3a2) */
/* WARNING: Removing unreachable block (ram,0x0006e362) */
/* WARNING: Removing unreachable block (ram,0x0006e33e) */
/* WARNING: Removing unreachable block (ram,0x0006e080) */
/* WARNING: Removing unreachable block (ram,0x0006e0a6) */
/* WARNING: Removing unreachable block (ram,0x0006e148) */
/* WARNING: Removing unreachable block (ram,0x0006e120) */
/* WARNING: Removing unreachable block (ram,0x0006e0f8) */
/* WARNING: Removing unreachable block (ram,0x0006e0ba) */
/* WARNING: Removing unreachable block (ram,0x0006e094) */

void resetMyStat(int param_1)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  short sVar10;
  int iVar11;
  short *psVar12;
  short *psVar13;
  short *psVar14;
  short *psVar15;
  short *psVar16;
  short *psVar17;
  short *psVar18;
  short *psVar19;
  short *psVar20;
  short *psVar21;
  undefined4 extraout_r2;
  int iVar22;
  short *psVar23;
  char cVar24;
  short sVar25;
  int iVar26;
  int iVar27;
  char *pcVar28;
  byte *pbVar29;
  char *pcVar30;
  uint uVar31;
  short sVar32;
  short sVar33;
  short sVar34;
  int *piVar35;
  int iVar36;
  short sVar37;
  int iVar38;
  int *piVar39;
  int iVar40;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  short *psStack_3c;
  int iStack_34;
  int iStack_30;
  short *psStack_28;
  
  iVar36 = DAT_0006d43c + 0x6d188;
  iVar26 = *(int *)(iVar36 + DAT_0006d440);
  uVar9 = 1;
  if (*(short *)(param_1 + 0xa6) != 1) {
    FUN_0006d95e();
    uVar9 = extraout_r2;
  }
  *(undefined1 *)(param_1 + 0xda) = 0;
  *(undefined1 *)(param_1 + 0xdb) = 0;
  *(undefined4 *)(param_1 + 0x20) = 10;
  *(undefined4 *)(param_1 + 0x28) = 10;
  *(undefined4 *)(param_1 + 0x34) = uVar9;
  *(undefined4 *)(param_1 + 0x38) = uVar9;
  *(undefined4 *)(param_1 + 0x3c) = uVar9;
  *(undefined4 *)(param_1 + 0x40) = uVar9;
  *(undefined4 *)(param_1 + 0x44) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 0x4c) = 0;
  *(undefined4 *)(param_1 + 0x50) = 0;
  *(undefined4 *)(param_1 + 0x54) = 0;
  *(undefined4 *)(param_1 + 0x58) = 0;
  *(undefined4 *)(param_1 + 0x5c) = 0;
  *(undefined4 *)(param_1 + 0x60) = 0;
  uVar3 = (undefined2)uVar9;
  *(undefined2 *)(param_1 + 0x70) = uVar3;
  *(undefined2 *)(param_1 + 0x78) = uVar3;
  *(undefined2 *)(param_1 + 0x7a) = uVar3;
  *(undefined2 *)(param_1 + 0x7c) = uVar3;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x66) = 0;
  *(undefined2 *)(param_1 + 0x68) = 0;
  *(undefined2 *)(param_1 + 0x6a) = 0;
  *(undefined2 *)(param_1 + 0x7e) = 0;
  *(undefined2 *)(param_1 + 0x80) = 0;
  iVar22 = (int)**(short **)(iVar36 + DAT_0006d444);
  iVar27 = *(int *)(iVar36 + DAT_0006d448);
  iVar7 = iVar27 + iVar22 * 0x24;
  *(short *)(param_1 + 0x90) = (short)*(char *)(iVar7 + 8);
  sVar32 = *(short *)(iVar7 + 8);
  if (**(char **)(iVar36 + DAT_0006d44c) != '\0') {
    sVar32 = sVar32 + 0x46;
  }
  *(short *)(param_1 + 0x90) = sVar32;
  iVar7 = **(short **)(iVar36 + DAT_0006d450) * 0x24;
  sVar5 = *(short *)(iVar27 + iVar7);
  if (sVar5 == 1) {
    iVar11 = (int)**(char **)(iVar36 + DAT_0006d454);
    iVar7 = (int)*(char *)(*(int *)(iVar36 + DAT_0006d458) + iVar11);
    sVar32 = *(short *)(*(int *)(iVar36 + DAT_0006d45c) + (iVar11 * 0x14 + iVar7) * 0x10 + 4);
    if (0x13 < iVar7) {
      sVar32 = *(short *)(*(int *)(iVar36 + DAT_0006d45c) + ((iVar11 + 1) * 0x14 + -1) * 0x10 + 4);
    }
    sVar32 = *(short *)(iVar27 + iVar22 * 0x24 + 8) + -1 + sVar32;
LAB_0006d2d0:
    *(short *)(param_1 + 0x90) = sVar32;
    if (199 < sVar32) {
      *(short *)(param_1 + 0x90) = 199;
    }
  }
  else {
    if (sVar5 == 2) {
      sVar5 = *(short *)(iVar27 + iVar7 + 8);
      sVar32 = *(short *)(**(int **)(iVar36 + DAT_0006d460) + 0x90);
LAB_0006d2ce:
      sVar32 = sVar32 + sVar5;
      goto LAB_0006d2d0;
    }
    if (sVar5 == 4) {
      if (*(char *)(param_1 + 0x12) != '\n') {
        sVar32 = *(short *)(**(int **)(iVar36 + DAT_0006d460) + 0x90) +
                 *(short *)(iVar27 + iVar7 + 8);
        *(short *)(param_1 + 0x90) = sVar32;
        if (199 < sVar32) {
          *(short *)(param_1 + 0x90) = 199;
        }
        *(undefined1 *)(param_1 + 0x12) = 4;
      }
    }
    else if (sVar5 == 5) {
      sVar32 = *(short *)(**(int **)(iVar36 + DAT_0006d460) + 0x90) + *(short *)(iVar27 + iVar7 + 8)
      ;
      sVar5 = **(short **)(iVar36 + DAT_0006d464);
      goto LAB_0006d2ce;
    }
  }
  if (*(short *)(iVar27 + iVar22 * 0x24) == 6) {
    sVar32 = **(short **)(iVar36 + DAT_0006d468);
    *(short *)(param_1 + 0x90) = sVar32;
    *(undefined1 *)(param_1 + 0x83) = 2;
  }
  iVar7 = (int)*(short *)(param_1 + 0x90);
  if (iVar7 == 1) {
    if (*(byte *)(param_1 + 0x12) - 9 < 2) {
switchD_0006d328_caseD_9:
      iVar22 = 0;
    }
    else {
      iVar22 = 2;
    }
    goto LAB_0006d354;
  }
  switch(*(undefined1 *)(param_1 + 0x12)) {
  default:
    iVar22 = (iVar7 + -1) * 5;
    break;
  case 3:
  case 4:
  case 5:
  case 7:
    iVar7 = iVar7 + -1;
    iVar22 = 0x14;
    goto LAB_0006d346;
  case 6:
    iVar22 = 0x32;
LAB_0006d346:
    iVar22 = iVar22 * iVar7;
    break;
  case 8:
    iVar22 = (iVar7 + -1) * 4;
    break;
  case 9:
  case 10:
    goto switchD_0006d328_caseD_9;
  }
LAB_0006d354:
  *(int *)(param_1 + 0x88) = iVar22;
  if ((int)*(char *)(param_1 + 0x82) - 1U < 4) {
    iVar7 = (int)sVar32;
    switch(*(char *)(param_1 + 0x82)) {
    case '\x01':
      sVar5 = __divsi3(iVar7,10);
      sVar5 = sVar5 * 5 + 0x32;
      *(undefined2 *)(param_1 + 0x68) = 300;
      goto LAB_0006d3fa;
    case '\x02':
      sVar5 = __divsi3(iVar7,10);
      sVar25 = sVar5 * 5 + 0x32;
      *(undefined2 *)(param_1 + 0x6a) = 300;
      sVar5 = 0;
      sVar6 = 0;
      sVar37 = 0;
      break;
    case '\x03':
      sVar5 = __divsi3(iVar7,10);
      sVar37 = sVar5 * 5 + 0x32;
      *(undefined2 *)(param_1 + 0x66) = 300;
      sVar25 = 0;
      sVar5 = 0;
      sVar6 = 0;
      break;
    case '\x04':
      sVar5 = __divsi3(iVar7,10);
      sVar6 = sVar5 * 5 + 0x32;
      *(undefined2 *)(param_1 + 100) = 300;
      sVar5 = 0;
      goto LAB_0006d3fc;
    }
  }
  else {
    sVar5 = 0;
LAB_0006d3fa:
    sVar6 = 0;
LAB_0006d3fc:
    sVar37 = 0;
    sVar25 = sVar37;
  }
  if (10 < *(byte *)(param_1 + 0x12)) goto LAB_0006d91e;
  iVar27 = (int)sVar37;
  iVar7 = (int)sVar6;
  iVar22 = (int)sVar5;
  switch(*(byte *)(param_1 + 0x12)) {
  default:
    iVar11 = (int)sVar32;
    iVar38 = iVar11 + 2;
    iVar36 = __divsi3(iVar38 * (iVar11 * 0x19 + 0x32),10);
    *(int *)(param_1 + 0x20) = iVar36 + 100;
    *(int *)(param_1 + 0x1c) = iVar36 + 100;
    *(int *)(param_1 + 0x28) = iVar11;
    *(int *)(param_1 + 0x24) = iVar11;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar40 = iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3 + 0x14;
    iVar36 = (iVar40 - iVar11) + -3;
    *(int *)(param_1 + 0x40) = iVar40;
    *(int *)(param_1 + 0x38) = iVar40;
    *(int *)(param_1 + 0x3c) = iVar36;
    *(int *)(param_1 + 0x34) = iVar36;
    uVar3 = __divsi3(iVar38 * iVar38 + 0x32,0xf);
    *(undefined2 *)(param_1 + 0x70) = uVar3;
    uVar3 = 0x50;
    goto LAB_0006d7bc;
  case 1:
    iVar11 = (int)sVar32;
    iVar40 = iVar11 + 2;
    iVar36 = __divsi3(iVar40 * (iVar11 * 0x19 + 0x32),10);
    uVar9 = __divsi3(iVar36 * 0xf + DAT_0006d8a8,10);
    *(undefined4 *)(param_1 + 0x20) = uVar9;
    *(undefined4 *)(param_1 + 0x1c) = uVar9;
    *(int *)(param_1 + 0x28) = iVar11;
    *(int *)(param_1 + 0x24) = iVar11;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar38 = iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3 + 0x14;
    iVar36 = (iVar38 - iVar11) + -3;
    *(int *)(param_1 + 0x40) = iVar38;
    *(int *)(param_1 + 0x38) = iVar38;
    *(int *)(param_1 + 0x3c) = iVar36;
    *(int *)(param_1 + 0x34) = iVar36;
    iVar40 = iVar40 * iVar40;
    goto LAB_0006d6e6;
  case 2:
    iVar11 = (int)sVar32;
    iVar40 = iVar11 + 2;
    iVar36 = __divsi3(iVar40 * (iVar11 * 0x19 + 0x32),10);
    iVar36 = (iVar36 + 100) / 2;
    *(int *)(param_1 + 0x20) = iVar36;
    *(int *)(param_1 + 0x1c) = iVar36;
    *(int *)(param_1 + 0x28) = iVar11;
    *(int *)(param_1 + 0x24) = iVar11;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar36 = iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3 + 0x14;
    *(int *)(param_1 + 0x40) = iVar36;
    *(int *)(param_1 + 0x38) = iVar36;
    iVar36 = iVar36 - iVar11;
    goto LAB_0006d7a0;
  case 3:
    iVar11 = (int)sVar32;
    iVar40 = iVar11 + 2;
    iVar36 = __divsi3(iVar40 * (iVar11 * 0x19 + 0x32),10);
    iVar36 = (iVar36 + 100) * 5;
    *(int *)(param_1 + 0x20) = iVar36;
    *(int *)(param_1 + 0x1c) = iVar36;
    *(int *)(param_1 + 0x28) = iVar11;
    *(int *)(param_1 + 0x24) = iVar11;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar36 = __divsi3((iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3) * 0x12 + 0x168,10);
    *(int *)(param_1 + 0x40) = iVar36;
    *(int *)(param_1 + 0x38) = iVar36;
    iVar36 = (iVar36 - iVar11) + -3;
    *(int *)(param_1 + 0x3c) = iVar36;
    *(int *)(param_1 + 0x34) = iVar36;
    uVar3 = __divsi3(iVar40 * iVar40 + 0x32,0xf);
    *(undefined2 *)(param_1 + 0x78) = 0x50;
    *(undefined2 *)(param_1 + 0x70) = uVar3;
    *(undefined2 *)(param_1 + 0x7c) = 0;
    *(undefined2 *)(param_1 + 0x7e) = 100;
    uVar9 = __divsi3(iVar36 * iVar27,100);
    *(undefined4 *)(param_1 + 0x48) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar7,100);
    *(undefined4 *)(param_1 + 0x44) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar22,100);
    *(undefined4 *)(param_1 + 0x4c) = uVar9;
    break;
  case 4:
  case 7:
    iVar11 = (int)sVar32;
    iVar40 = iVar11 + 2;
    iVar36 = __divsi3(iVar40 * (iVar11 * 0x19 + 0x32),10);
    iVar36 = __divsi3(iVar36 * 0xf + DAT_0006d8a8,10);
    *(int *)(param_1 + 0x20) = iVar36 * 5;
    *(int *)(param_1 + 0x1c) = iVar36 * 5;
    *(int *)(param_1 + 0x28) = iVar11;
    *(int *)(param_1 + 0x24) = iVar11;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar36 = __divsi3((iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3) * 0x12 + 0x168,10);
    *(int *)(param_1 + 0x40) = iVar36;
    *(int *)(param_1 + 0x38) = iVar36;
    iVar40 = iVar40 * iVar40;
    iVar36 = (iVar36 - iVar11) + -3;
    *(int *)(param_1 + 0x3c) = iVar36;
    *(int *)(param_1 + 0x34) = iVar36;
LAB_0006d6e6:
    uVar3 = __divsi3(iVar40 + 0x32,0xf);
    *(undefined2 *)(param_1 + 0x78) = 0x3c;
    *(undefined2 *)(param_1 + 0x7c) = 0;
    *(undefined2 *)(param_1 + 0x70) = uVar3;
    *(undefined2 *)(param_1 + 0x7e) = 200;
    uVar9 = __divsi3(iVar36 * iVar27,100);
    *(undefined4 *)(param_1 + 0x48) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar7,100);
    *(undefined4 *)(param_1 + 0x44) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar22,100);
    *(undefined4 *)(param_1 + 0x4c) = uVar9;
    break;
  case 5:
    iVar11 = (int)sVar32;
    iVar40 = iVar11 + 2;
    iVar36 = __divsi3(iVar40 * (iVar11 * 0x19 + 0x32),10);
    iVar36 = ((iVar36 + 100) / 2) * 5;
    *(int *)(param_1 + 0x20) = iVar36;
    *(int *)(param_1 + 0x1c) = iVar36;
    *(int *)(param_1 + 0x28) = iVar11;
    *(int *)(param_1 + 0x24) = iVar11;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar36 = __divsi3((iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3) * 0x12 + 0x168,10);
    *(int *)(param_1 + 0x40) = iVar36;
    *(int *)(param_1 + 0x38) = iVar36;
    iVar36 = iVar36 - iVar11;
LAB_0006d7a0:
    iVar36 = iVar36 + -3;
    *(int *)(param_1 + 0x3c) = iVar36;
    *(int *)(param_1 + 0x34) = iVar36;
    uVar3 = __divsi3(iVar40 * iVar40 + 0x32,0xf);
    *(undefined2 *)(param_1 + 0x70) = uVar3;
    uVar3 = 0x3c;
LAB_0006d7bc:
    *(undefined2 *)(param_1 + 0x78) = uVar3;
    *(undefined2 *)(param_1 + 0x7c) = 0;
    *(undefined2 *)(param_1 + 0x7e) = 100;
LAB_0006d8e6:
    uVar9 = __divsi3(iVar36 * iVar27,100);
    *(undefined4 *)(param_1 + 0x48) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar7,100);
    *(undefined4 *)(param_1 + 0x44) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar22,100);
    *(undefined4 *)(param_1 + 0x4c) = uVar9;
    break;
  case 6:
    iVar11 = (int)sVar32;
    iVar36 = __divsi3(iVar11 * iVar11 * 0x69 + DAT_0006d8ac,10);
    iVar36 = iVar36 * 10;
    *(int *)(param_1 + 0x20) = iVar36;
    *(int *)(param_1 + 0x1c) = iVar36;
    if (iVar11 < 0x14) {
      uVar9 = __divsi3(iVar36,3);
      *(undefined4 *)(param_1 + 0x20) = uVar9;
    }
    uVar9 = __divsi3(*(int *)(param_1 + 0x20) * 7,10);
    *(undefined4 *)(param_1 + 0x20) = uVar9;
    *(undefined4 *)(param_1 + 0x1c) = uVar9;
    iVar36 = __divsi3(iVar11 * 0x1b,10);
    sVar32 = __divsi3(iVar11,0x1e);
    sVar5 = __divsi3(iVar11,5);
    iVar40 = __divsi3((iVar36 + (int)sVar5 * (int)sVar32 + iVar11 * 3) * 0x12 + 0x168,10);
    iVar36 = (iVar40 - iVar11) + -3;
    *(int *)(param_1 + 0x40) = iVar40;
    *(int *)(param_1 + 0x38) = iVar40;
    *(int *)(param_1 + 0x3c) = iVar36;
    *(int *)(param_1 + 0x34) = iVar36;
    iVar11 = __divsi3((iVar11 * 0x12 + 0x24) * (iVar11 + 2),10);
    uVar3 = __divsi3(iVar11 + 100,0x28);
    *(undefined2 *)(param_1 + 0x78) = 0x50;
    *(undefined2 *)(param_1 + 0x7c) = 0;
    *(undefined2 *)(param_1 + 0x70) = uVar3;
    *(undefined2 *)(param_1 + 0x7e) = 200;
    uVar9 = __divsi3(iVar36 * iVar27,100);
    *(undefined4 *)(param_1 + 0x48) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar7,100);
    *(undefined4 *)(param_1 + 0x44) = uVar9;
    uVar9 = __divsi3(iVar36 * iVar22,100);
    *(undefined4 *)(param_1 + 0x4c) = uVar9;
    break;
  case 10:
    *(undefined4 *)(param_1 + 0x20) = 1;
    *(undefined4 *)(param_1 + 0x1c) = 1;
    *(undefined4 *)(param_1 + 0x28) = 1;
    *(undefined4 *)(param_1 + 0x24) = 1;
    iVar36 = __divsi3((int)*(short *)(**(int **)(iVar36 + DAT_0006dbd4) + 0x20),5);
    *(int *)(param_1 + 0x34) = iVar36;
    *(int *)(param_1 + 0x38) = iVar36;
    *(undefined2 *)(param_1 + 0x70) = 0;
    *(undefined2 *)(param_1 + 0x7c) = 0;
    *(undefined2 *)(param_1 + 0x78) = 100;
    *(undefined2 *)(param_1 + 0x7e) = 200;
    goto LAB_0006d8e6;
  }
  uVar9 = __divsi3(iVar36 * sVar25,100);
  *(undefined4 *)(param_1 + 0x50) = uVar9;
LAB_0006d91e:
  if (*(short *)(iVar26 + *(short *)(param_1 + 2) * 0x1a + 2) != 1) {
    FUN_0006f832();
  }
  iVar7 = *(int *)(param_1 + 0x38);
  iVar36 = __divsi3(iVar7,0xfffffffb);
  iVar7 = iVar7 + iVar36;
  iVar22 = *(int *)(param_1 + 0x34);
  *(int *)(param_1 + 0x38) = iVar7;
  iVar36 = __divsi3(iVar22,0xfffffffb);
  iVar22 = iVar22 + iVar36;
  *(int *)(param_1 + 0x34) = iVar22;
  *(int *)(param_1 + 0x3c) = iVar22;
  *(int *)(param_1 + 0x40) = iVar7;
  FUN_0006f832();
  pcVar28 = *(char **)(iVar7 + DAT_0006dbd8);
  iVar36 = *(int *)(iVar7 + DAT_0006dbdc) + *pcVar28 * 0xc;
  *(int *)(param_1 + 0x20) = (int)*(short *)(iVar36 + 8);
  piVar39 = *(int **)(iVar7 + DAT_0006dbe0);
  *piVar39 = 0;
  *(int *)(param_1 + 0x28) = (int)*(short *)(iVar36 + 10);
  piVar35 = *(int **)(iVar7 + DAT_0006dbe4);
  *(undefined1 *)(param_1 + 0x2c) = 1;
  *(undefined1 *)(param_1 + 0x2d) = 1;
  iVar36 = DAT_0006dbe8;
  *piVar35 = 0;
  psVar12 = *(short **)(iVar7 + iVar36);
  *psVar12 = 0;
  psVar13 = *(short **)(iVar7 + DAT_0006dbec);
  *psVar13 = 0;
  psVar14 = *(short **)(iVar7 + DAT_0006dbf0);
  *psVar14 = 0;
  psVar15 = *(short **)(iVar7 + DAT_0006dbf4);
  *psVar15 = 0;
  psVar16 = *(short **)(iVar7 + DAT_0006dbf8);
  *psVar16 = 0;
  psVar17 = *(short **)(iVar7 + DAT_0006dbfc);
  *psVar17 = 0;
  psVar18 = *(short **)(iVar7 + DAT_0006dc00);
  *psVar18 = 0;
  psVar19 = *(short **)(iVar7 + DAT_0006dc04);
  *psVar19 = 0;
  psVar20 = *(short **)(iVar7 + DAT_0006dc08);
  *(undefined4 *)(param_1 + 0x34) = 1;
  *(undefined4 *)(param_1 + 0x38) = 1;
  *psVar20 = 0;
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
  *(undefined2 *)(param_1 + 0x70) = 1;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x66) = 0;
  *(undefined2 *)(param_1 + 0x68) = 0;
  *(undefined2 *)(param_1 + 0x6a) = 0;
  *(undefined2 *)(param_1 + 0x78) = 100;
  *(undefined2 *)(param_1 + 0x7a) = 0;
  *(undefined2 *)(param_1 + 0x7c) = 0;
  *(undefined2 *)(param_1 + 0x7e) = 0x28;
  *(undefined2 *)(param_1 + 0x80) = 0;
  psVar21 = *(short **)(iVar7 + DAT_0006dc0c);
  iStack_34 = 0;
  if (-1 < psVar21[0x9f]) {
    iStack_34 = getItemWeaponStyle((int)*(char *)(psVar21[0x9f] * 9 + *(int *)(iVar7 + DAT_0006dc10)
                                                 ));
  }
  iStack_30 = 0;
  if (-1 < psVar21[0xd4]) {
    iStack_30 = getItemWeaponStyle((int)*(char *)(psVar21[0xd4] * 9 + *(int *)(iVar7 + DAT_0006dc10)
                                                 ));
  }
  pbVar29 = *(byte **)(iVar7 + DAT_0006dc14);
  bVar1 = *pbVar29;
  if (-1 < (int)((uint)bVar1 << 0x18)) {
    iVar22 = *(int *)(iVar7 + DAT_0006dc18);
    psVar23 = (short *)(param_1 + 0x78);
    iVar36 = *(int *)(iVar7 + DAT_0006dc10);
    sVar32 = *psVar23 - (short)*(char *)(*(char *)(psVar21[0x9f] * 9 + iVar36) * 2 + iVar22);
    *psVar23 = sVar32;
    if (bVar1 - 3 < 2) {
      *psVar23 = sVar32 - *(char *)(*(char *)(psVar21[0xd4] * 9 + iVar36) * 2 + iVar22);
    }
  }
  *(undefined1 *)(param_1 + 0x82) = 0;
  uVar4 = getCharSetType();
  *(char *)(param_1 + 0x83) =
       (char)*(undefined2 *)
              (iVar26 + (short)(uVar4 & (short)~((short)uVar4 >> 0xf) >> 0xf) * 0x1a + 6);
  iVar36 = *(short *)(param_1 + 0x90) + -1;
  iVar22 = *(int *)(iVar7 + DAT_0006dc1c) + *pcVar28 * 4;
  *(int *)(param_1 + 0x20) =
       *(int *)(param_1 + 0x20) + iVar36 * *(char *)(*pcVar28 * 4 + *(int *)(iVar7 + DAT_0006dc1c));
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + iVar36 * *(char *)(iVar22 + 1);
  iVar26 = __divsi3(iVar36 * *(char *)(iVar22 + 2),10);
  *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + iVar26;
  *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + iVar26;
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + iVar26;
  *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + iVar26;
  sVar32 = __divsi3(iVar36 * *(char *)(iVar22 + 3),10);
  *(short *)(param_1 + 0x70) = sVar32 + *(short *)(param_1 + 0x70);
  iVar36 = 0;
  iVar26 = *(int *)(iVar7 + DAT_0006dc20);
  do {
    puVar8 = (undefined1 *)(iVar36 + iVar26);
    iVar36 = iVar36 + 1;
    *puVar8 = 0;
  } while (iVar36 != 0x62);
  if (*psVar21 < 0) {
    FUN_0006e534();
  }
  iStack_54 = *piVar35;
  sVar32 = *psVar16;
  iStack_50 = *piVar39;
  sVar5 = *psVar12;
  sVar6 = *psVar14;
  sVar25 = *psVar13;
  sVar37 = *psVar15;
  sVar34 = *psVar17;
  cVar24 = '\0';
  psStack_3c = psVar21;
  do {
    if (cVar24 == '\0') {
      sVar10 = *(short *)(*(int *)(iVar7 + DAT_0006dc24) + *psVar21 * 0x1a + 8);
    }
    else {
      sVar10 = *(short *)(*(int *)(iVar7 + DAT_0006dc24) + *psVar21 * 0x1a + 0xc);
    }
    sVar33 = psStack_3c[10];
    switch(sVar10) {
    case 0:
      iStack_50 = iStack_50 + sVar33;
      break;
    case 1:
      iStack_54 = iStack_54 + sVar33;
      break;
    case 2:
      break;
    case 3:
      break;
    case 4:
      psVar23 = (short *)(param_1 + 0x70);
      goto LAB_0006ddea;
    case 5:
      break;
    case 6:
      break;
    case 7:
      break;
    case 8:
      break;
    case 9:
      psVar23 = (short *)(param_1 + 100);
      goto LAB_0006ddea;
    case 10:
      psVar23 = (short *)(param_1 + 0x66);
      goto LAB_0006ddea;
    case 0xb:
      psVar23 = (short *)(param_1 + 0x68);
      goto LAB_0006ddea;
    case 0xc:
      psVar23 = (short *)(param_1 + 0x6a);
      goto LAB_0006ddea;
    case 0xd:
      psVar23 = (short *)(param_1 + 0x80);
      goto LAB_0006ddea;
    case 0xe:
      psVar23 = (short *)(param_1 + 0x7c);
      goto LAB_0006ddea;
    case 0xf:
      psVar23 = (short *)(param_1 + 0x7e);
LAB_0006ddea:
      *psVar23 = *psVar23 + sVar33;
      break;
    case 0x10:
      sVar34 = sVar33 + sVar34;
      break;
    case 0x11:
      psVar23 = psVar18;
      goto LAB_0006de42;
    case 0x12:
      pcVar30 = (char *)(param_1 + 0x2c);
      goto LAB_0006de34;
    case 0x13:
      pcVar30 = (char *)(param_1 + 0x2d);
LAB_0006de34:
      *pcVar30 = *pcVar30 + (char)sVar33;
      break;
    case 0x14:
      psVar23 = psVar19;
      goto LAB_0006de42;
    case 0x15:
      psVar23 = psVar20;
LAB_0006de42:
      *psVar23 = sVar33 + *psVar23;
      break;
    case 0x16:
      sVar6 = sVar33 + sVar6;
      sVar5 = sVar33 + sVar5;
      sVar25 = sVar33 + sVar25;
      goto LAB_0006de6a;
    case 0x17:
      *(short *)(param_1 + 100) = *(short *)(param_1 + 100) + sVar33;
      *(short *)(param_1 + 0x66) = *(short *)(param_1 + 0x66) + sVar33;
      *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + sVar33;
      *(short *)(param_1 + 0x6a) = *(short *)(param_1 + 0x6a) + sVar33;
      break;
    case 0x19:
      sVar5 = sVar33 + sVar5;
      break;
    case 0x1a:
      sVar25 = sVar33 + sVar25;
      break;
    case 0x1b:
      sVar6 = sVar33 + sVar6;
      break;
    case 0x1c:
LAB_0006de6a:
      sVar37 = sVar33 + sVar37;
      break;
    case 0x1d:
      iVar36 = (int)sVar33;
      if ('\0' < *(char *)(*(int *)(iVar7 + DAT_0006e1c0) + iVar36)) {
        *(char *)(iVar26 + iVar36) = *(char *)(iVar26 + iVar36) + '\x01';
      }
      break;
    case 0x1e:
      sVar32 = sVar33 + sVar32;
      break;
    case 0x1f:
      *(char *)(param_1 + 0x83) = *(char *)(param_1 + 0x83) + (char)sVar33;
      break;
    case 0x21:
      iVar36 = (int)sVar33;
      *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + iVar36;
      *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + iVar36;
      *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + iVar36;
      *(int *)(param_1 + 0x40) = (int)sVar33 + *(int *)(param_1 + 0x40);
    }
    cVar24 = cVar24 + '\x01';
    psStack_3c = psStack_3c + 1;
  } while (cVar24 != '\x02');
  *psVar16 = sVar32;
  *piVar39 = iStack_50;
  *piVar35 = iStack_54;
  *psVar13 = sVar25;
  *psVar12 = sVar5;
  *psVar15 = sVar37;
  *psVar17 = sVar34;
  *psVar14 = sVar6;
  if (*(byte *)(psVar21 + 0xc) < 0x80) {
    sVar32 = *psVar16;
    sVar5 = *psVar12;
    sVar6 = *psVar14;
    iStack_4c = 0;
    sVar25 = *psVar13;
    sVar37 = *psVar15;
    psStack_3c = psVar21;
    do {
      cVar24 = *(char *)((int)psVar21 + iStack_4c + 0x18);
      sVar10 = (short)cVar24;
      sVar33 = psStack_3c[0xf];
      switch(cVar24) {
      case '\0':
        iStack_50 = iStack_50 + sVar33;
        break;
      case '\x01':
        iStack_54 = iStack_54 + sVar33;
        break;
      case '\x02':
        break;
      case '\x03':
        break;
      case '\x04':
        psVar23 = (short *)(param_1 + 0x70);
        goto LAB_0006e018;
      case '\x05':
        *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x44) + (int)sVar33;
        *(int *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + (int)sVar33;
        break;
      case '\x06':
        *(int *)(param_1 + 0x48) = *(int *)(param_1 + 0x48) + (int)sVar33;
        *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + (int)sVar33;
        break;
      case '\a':
        *(int *)(param_1 + 0x4c) = *(int *)(param_1 + 0x4c) + (int)sVar33;
        *(int *)(param_1 + 0x5c) = *(int *)(param_1 + 0x5c) + (int)sVar33;
        break;
      case '\b':
        *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + (int)sVar33;
        *(int *)(param_1 + 0x60) = *(int *)(param_1 + 0x60) + (int)sVar33;
        break;
      case '\t':
        psVar23 = (short *)(param_1 + 100);
        goto LAB_0006e018;
      case '\n':
        psVar23 = (short *)(param_1 + 0x66);
        goto LAB_0006e018;
      case '\v':
        psVar23 = (short *)(param_1 + 0x68);
        goto LAB_0006e018;
      case '\f':
        psVar23 = (short *)(param_1 + 0x6a);
        goto LAB_0006e018;
      case '\r':
        psVar23 = (short *)(param_1 + 0x80);
        goto LAB_0006e018;
      case '\x0e':
        psVar23 = (short *)(param_1 + 0x7c);
        goto LAB_0006e018;
      case '\x0f':
        psVar23 = (short *)(param_1 + 0x7e);
LAB_0006e018:
        *psVar23 = *psVar23 + sVar33;
        break;
      case '\x10':
        sVar34 = sVar33 + sVar34;
        break;
      case '\x11':
        psVar23 = psVar18;
        goto LAB_0006e070;
      case '\x12':
        pcVar30 = (char *)(param_1 + 0x2c);
        goto LAB_0006e062;
      case '\x13':
        pcVar30 = (char *)(param_1 + 0x2d);
LAB_0006e062:
        *pcVar30 = *pcVar30 + (char)sVar33;
        break;
      case '\x14':
        psVar23 = psVar19;
        goto LAB_0006e070;
      case '\x15':
        psVar23 = psVar20;
LAB_0006e070:
        *psVar23 = sVar33 + *psVar23;
        break;
      case '\x16':
        sVar6 = sVar33 + sVar6;
        sVar5 = sVar33 + sVar5;
        sVar25 = sVar33 + sVar25;
        goto LAB_0006e1b8;
      case '\x17':
        *(short *)(param_1 + 100) = *(short *)(param_1 + 100) + sVar33;
        *(short *)(param_1 + 0x66) = *(short *)(param_1 + 0x66) + sVar33;
        *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + sVar33;
        *(short *)(param_1 + 0x6a) = *(short *)(param_1 + 0x6a) + sVar33;
        break;
      case '\x19':
        sVar5 = sVar33 + sVar5;
        break;
      case '\x1a':
        sVar25 = sVar33 + sVar25;
        break;
      case '\x1b':
        sVar6 = sVar33 + sVar6;
        break;
      case '\x1c':
LAB_0006e1b8:
        sVar37 = sVar33 + sVar37;
        break;
      case '\x1d':
        iVar36 = (int)sVar33;
        if ('\0' < *(char *)(*(int *)(iVar7 + DAT_0006e4e8) + iVar36)) {
          *(char *)(iVar26 + iVar36) = *(char *)(iVar26 + iVar36) + '\x01';
        }
        break;
      case '\x1e':
        sVar32 = sVar33 + sVar32;
        break;
      case '\x1f':
        *(char *)(param_1 + 0x83) = (char)sVar33 + *(char *)(param_1 + 0x83);
        break;
      case '!':
        iVar36 = (int)sVar33;
        *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + iVar36;
        *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + iVar36;
        *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + iVar36;
        *(int *)(param_1 + 0x40) = (int)sVar33 + *(int *)(param_1 + 0x40);
      }
      iStack_4c = iStack_4c + 1;
      psStack_3c = psStack_3c + 1;
    } while (iStack_4c != 6);
    *psVar16 = sVar32;
    *piVar39 = iStack_50;
    *piVar35 = iStack_54;
    *psVar13 = sVar25;
    *psVar12 = sVar5;
    *psVar15 = sVar37;
    *psVar14 = sVar6;
    *psVar17 = sVar34;
  }
  psStack_28 = psVar21;
  for (cVar24 = '\0'; cVar24 < (char)psVar21[2]; cVar24 = cVar24 + '\x01') {
    if (psStack_28[3] < 0) goto switchD_0006e2de_caseD_18;
    sVar32 = psStack_28[3] + (short)DAT_0006e4ec;
    iVar36 = getWeaponItemType((int)*psVar21);
    if (iVar36 == 0) {
      iVar36 = sVar32 * 8;
      sVar10 = *(short *)(iVar36 + *(int *)(iVar7 + DAT_0006e4f0));
      sVar33 = *(short *)(*(int *)(iVar7 + DAT_0006e4f0) + iVar36 + 2);
    }
    else if (iVar36 == 1) {
      iVar36 = *(int *)(iVar7 + DAT_0006e4f0) + sVar32 * 8;
      sVar10 = *(short *)(iVar36 + 4);
      sVar33 = *(short *)(iVar36 + 6);
    }
    switch(sVar10) {
    case 0:
      *piVar39 = *piVar39 + (int)sVar33;
      break;
    case 1:
      *piVar35 = *piVar35 + (int)sVar33;
      break;
    case 2:
      break;
    case 3:
      break;
    case 4:
      psVar23 = (short *)(param_1 + 0x70);
      goto LAB_0006e474;
    case 5:
      break;
    case 6:
      break;
    case 7:
      break;
    case 8:
      break;
    case 9:
      psVar23 = (short *)(param_1 + 100);
      goto LAB_0006e474;
    case 10:
      psVar23 = (short *)(param_1 + 0x66);
      goto LAB_0006e474;
    case 0xb:
      psVar23 = (short *)(param_1 + 0x68);
      goto LAB_0006e474;
    case 0xc:
      psVar23 = (short *)(param_1 + 0x6a);
      goto LAB_0006e474;
    case 0xd:
      psVar23 = (short *)(param_1 + 0x80);
      goto LAB_0006e474;
    case 0xe:
      psVar23 = (short *)(param_1 + 0x7c);
      goto LAB_0006e474;
    case 0xf:
      psVar23 = (short *)(param_1 + 0x7e);
LAB_0006e474:
      *psVar23 = sVar33 + *psVar23;
      break;
    case 0x10:
      psVar23 = psVar17;
      goto LAB_0006e4a2;
    case 0x11:
      psVar23 = psVar18;
      goto LAB_0006e482;
    case 0x12:
      pcVar30 = (char *)(param_1 + 0x2c);
      goto LAB_0006e512;
    case 0x13:
      pcVar30 = (char *)(param_1 + 0x2d);
      goto LAB_0006e512;
    case 0x14:
      psVar23 = psVar19;
      goto LAB_0006e498;
    case 0x15:
      psVar23 = psVar20;
      goto LAB_0006e4a2;
    case 0x16:
      *psVar12 = sVar33 + *psVar12;
      *psVar13 = sVar33 + *psVar13;
      *psVar14 = sVar33 + *psVar14;
      sVar32 = *psVar15;
      psVar23 = psVar15;
      goto LAB_0006e4c6;
    case 0x17:
      *(short *)(param_1 + 100) = sVar33 + *(short *)(param_1 + 100);
      *(short *)(param_1 + 0x66) = sVar33 + *(short *)(param_1 + 0x66);
      *(short *)(param_1 + 0x68) = sVar33 + *(short *)(param_1 + 0x68);
      *(short *)(param_1 + 0x6a) = sVar33 + *(short *)(param_1 + 0x6a);
      break;
    case 0x19:
      psVar23 = psVar12;
      goto LAB_0006e498;
    case 0x1a:
      psVar23 = psVar13;
LAB_0006e4a2:
      sVar32 = *psVar23;
LAB_0006e4c6:
      *psVar23 = sVar33 + sVar32;
      break;
    case 0x1b:
      psVar23 = psVar14;
      goto LAB_0006e482;
    case 0x1c:
      psVar23 = psVar15;
LAB_0006e498:
      *psVar23 = sVar33 + *psVar23;
      break;
    case 0x1d:
      iVar36 = (int)sVar33;
      if ('\0' < *(char *)(*(int *)(iVar7 + DAT_0006e728) + iVar36)) {
        *(char *)(iVar26 + iVar36) = *(char *)(iVar26 + iVar36) + '\x01';
      }
      break;
    case 0x1e:
      psVar23 = psVar16;
LAB_0006e482:
      *psVar23 = sVar33 + *psVar23;
      break;
    case 0x1f:
      pcVar30 = (char *)(param_1 + 0x83);
LAB_0006e512:
      *pcVar30 = (char)sVar33 + *pcVar30;
      break;
    case 0x21:
      iVar36 = (int)sVar33;
      *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + iVar36;
      *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + iVar36;
      *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + iVar36;
      *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + (int)sVar33;
    }
switchD_0006e2de_caseD_18:
    psStack_28 = psStack_28 + 1;
  }
  FUN_0006db62();
  cVar24 = '\0';
  do {
    iVar36 = equipSetItemTypeCount((int)cVar24);
    if (1 < iVar36) {
      iVar22 = getSetBonusIdx((int)cVar24);
      for (iVar27 = 0; iVar27 + iVar22 < iVar22 + iVar36 + -1; iVar27 = iVar27 + 1) {
        uVar3 = *(undefined2 *)(iVar22 * 8 + *(int *)(iVar7 + DAT_0006e72c) + iVar27 * 8 + 4);
        sVar32 = getSetBonusValue(iVar27 + iVar22,(int)psVar21[8]);
        switch(uVar3) {
        case 0:
          *piVar39 = *piVar39 + (int)sVar32;
          break;
        case 1:
          *piVar35 = *piVar35 + (int)sVar32;
          break;
        case 2:
          *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + (int)sVar32;
          *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + (int)sVar32;
          break;
        case 3:
          goto LAB_0006e67a;
        case 4:
          psVar23 = (short *)(param_1 + 0x70);
          goto LAB_0006e604;
        case 5:
          *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x44) + (int)sVar32;
          *(int *)(param_1 + 0x54) = *(int *)(param_1 + 0x54) + (int)sVar32;
          break;
        case 6:
          *(int *)(param_1 + 0x48) = *(int *)(param_1 + 0x48) + (int)sVar32;
          *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x58) + (int)sVar32;
          break;
        case 7:
          *(int *)(param_1 + 0x4c) = *(int *)(param_1 + 0x4c) + (int)sVar32;
          *(int *)(param_1 + 0x5c) = *(int *)(param_1 + 0x5c) + (int)sVar32;
          break;
        case 8:
          *(int *)(param_1 + 0x50) = *(int *)(param_1 + 0x50) + (int)sVar32;
          *(int *)(param_1 + 0x60) = *(int *)(param_1 + 0x60) + (int)sVar32;
          break;
        case 9:
          psVar23 = (short *)(param_1 + 100);
          goto LAB_0006e604;
        case 10:
          psVar23 = (short *)(param_1 + 0x66);
          goto LAB_0006e604;
        case 0xb:
          psVar23 = (short *)(param_1 + 0x68);
          goto LAB_0006e604;
        case 0xc:
          psVar23 = (short *)(param_1 + 0x6a);
          goto LAB_0006e604;
        case 0xd:
          psVar23 = (short *)(param_1 + 0x80);
          goto LAB_0006e604;
        case 0xe:
          psVar23 = (short *)(param_1 + 0x7c);
          goto LAB_0006e604;
        case 0xf:
          psVar23 = (short *)(param_1 + 0x7e);
LAB_0006e604:
          *psVar23 = sVar32 + *psVar23;
          break;
        case 0x10:
          psVar23 = psVar17;
          goto LAB_0006e5ee;
        case 0x11:
          psVar23 = psVar18;
          goto LAB_0006e5ee;
        case 0x12:
          pcVar30 = (char *)(param_1 + 0x2c);
          goto LAB_0006e642;
        case 0x13:
          pcVar30 = (char *)(param_1 + 0x2d);
LAB_0006e642:
          *pcVar30 = (char)sVar32 + *pcVar30;
          break;
        case 0x14:
          psVar23 = psVar19;
          goto LAB_0006e5ee;
        case 0x15:
          psVar23 = psVar20;
          goto LAB_0006e5ee;
        case 0x16:
          *psVar12 = sVar32 + *psVar12;
          *psVar13 = sVar32 + *psVar13;
          *psVar14 = sVar32 + *psVar14;
        case 0x1c:
          psVar23 = psVar15;
          goto LAB_0006e5ee;
        case 0x17:
          *(short *)(param_1 + 100) = sVar32 + *(short *)(param_1 + 100);
          *(short *)(param_1 + 0x66) = sVar32 + *(short *)(param_1 + 0x66);
          *(short *)(param_1 + 0x68) = sVar32 + *(short *)(param_1 + 0x68);
          *(short *)(param_1 + 0x6a) = sVar32 + *(short *)(param_1 + 0x6a);
          break;
        case 0x19:
          psVar23 = psVar12;
          goto LAB_0006e5ee;
        case 0x1a:
          psVar23 = psVar13;
          goto LAB_0006e5ee;
        case 0x1b:
          psVar23 = psVar14;
          goto LAB_0006e5ee;
        case 0x1d:
          iVar11 = (int)sVar32;
          if ('\0' < *(char *)(*(int *)(iVar7 + DAT_0006e728) + iVar11)) {
            *(char *)(iVar26 + iVar11) = *(char *)(iVar26 + iVar11) + '\x01';
          }
          break;
        case 0x1e:
          psVar23 = psVar16;
LAB_0006e5ee:
          *psVar23 = sVar32 + *psVar23;
          break;
        case 0x1f:
          *(char *)(param_1 + 0x83) = (char)sVar32 + *(char *)(param_1 + 0x83);
          break;
        case 0x21:
          *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + (int)sVar32;
          *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + (int)sVar32;
LAB_0006e67a:
          *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + (int)sVar32;
          *(int *)(param_1 + 0x40) = *(int *)(param_1 + 0x40) + (int)sVar32;
        }
      }
    }
    cVar24 = cVar24 + '\x01';
  } while (cVar24 != '\x1d');
  if ((0 < *(int *)(param_1 + 0x34)) && (*(int *)(param_1 + 0x38) <= *(int *)(param_1 + 0x34))) {
    *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x38) + -1;
  }
  if ((0 < *(int *)(param_1 + 0x3c)) && (*(int *)(param_1 + 0x40) <= *(int *)(param_1 + 0x3c))) {
    *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x40) + -1;
  }
  sVar34 = *psVar12 + **(short **)(iVar7 + DAT_0006e8f0);
  **(short **)(iVar7 + DAT_0006e8f4) = sVar34;
  sVar25 = *psVar13 + **(short **)(iVar7 + DAT_0006e8f8);
  sVar32 = *psVar14;
  **(short **)(iVar7 + DAT_0006e8fc) = sVar25;
  sVar32 = sVar32 + **(short **)(iVar7 + DAT_0006e900);
  **(short **)(iVar7 + DAT_0006e904) = sVar32;
  iVar36 = (int)sVar32;
  sVar37 = *psVar15 + **(short **)(iVar7 + DAT_0006e908);
  **(short **)(iVar7 + DAT_0006e90c) = sVar37;
  sVar5 = __divsi3((int)*(short *)(param_1 + 0x90),10);
  sVar32 = *psVar16;
  sVar6 = __divsi3(iVar36,10);
  *psVar16 = sVar5 + sVar32 + sVar6;
  bVar1 = *pbVar29;
  if ((char)bVar1 < '\0') {
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  else {
    if (4 < bVar1) goto LAB_0006e8a4;
    iVar22 = *(int *)(param_1 + 0x38);
    switch(bVar1) {
    default:
      iVar27 = (int)sVar34;
      break;
    case 2:
      iVar27 = iVar36;
      break;
    case 3:
    case 4:
      iVar27 = sVar25 + 300;
      uVar9 = __divsi3(iVar27 * *(int *)(param_1 + 0x34),300);
      *(undefined4 *)(param_1 + 0x34) = uVar9;
      uVar9 = __divsi3(iVar27 * iVar22,300);
      *(undefined4 *)(param_1 + 0x38) = uVar9;
      uVar9 = __divsi3(iVar27 * *(int *)(param_1 + 0x3c),300);
      *(undefined4 *)(param_1 + 0x3c) = uVar9;
      uVar9 = __divsi3(iVar27 * *(int *)(param_1 + 0x40),300);
      *(undefined4 *)(param_1 + 0x40) = uVar9;
      goto LAB_0006e8a4;
    }
    uVar9 = __divsi3((iVar27 + 300) * *(int *)(param_1 + 0x34),300);
    *(undefined4 *)(param_1 + 0x34) = uVar9;
    uVar9 = __divsi3((iVar27 + 300) * iVar22,300);
    *(undefined4 *)(param_1 + 0x38) = uVar9;
  }
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x40) = 0;
LAB_0006e8a4:
  iVar22 = (int)sVar37;
  if (*pcVar28 == '\0') {
    *(short *)(param_1 + 0x70) = sVar37 / 2 + *(short *)(param_1 + 0x70);
    iVar36 = iVar36 << 1;
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar22 * 8;
  }
  else if (*pcVar28 == '\x01') {
    sVar32 = __divsi3(iVar22,3);
    *(short *)(param_1 + 0x70) = sVar32 + *(short *)(param_1 + 0x70);
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar22 * 10;
  }
  else {
    sVar32 = __divsi3(iVar22,3);
    *(short *)(param_1 + 0x70) = sVar32 + *(short *)(param_1 + 0x70);
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar22 * 8;
    iVar36 = iVar36 * 3;
  }
  iVar22 = DAT_0006eccc;
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + iVar36;
  iVar36 = *(int *)(iVar7 + iVar22);
  if (*pbVar29 - 3 < 2) {
    psVar12 = (short *)(param_1 + 0x78);
    *psVar12 = *psVar12 - (short)*(char *)(*(int *)(iVar7 + DAT_0006ecd0) + 3);
    uVar31 = (uint)*(byte *)(iVar36 + 0x43);
    if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
      bVar1 = *(byte *)(iVar26 + 0x43);
      iVar22 = getPassiveSkillDetailDataIndex(0x43);
      iVar22 = *(int *)(iVar7 + DAT_0006ecd4) + iVar22 * 5;
      *psVar12 = (short)(char)(((uint)*(byte *)(iVar22 + 1) * (bVar1 + uVar31 & 0xff) +
                               (uint)*(byte *)(iVar22 + 2)) * 0x1000000 >> 0x18) + *psVar12;
    }
  }
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + *piVar39;
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + *piVar35;
  uVar31 = (uint)*(byte *)(iVar36 + 0x58);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    uVar31 = *(byte *)(iVar26 + 0x58) + uVar31;
    iVar22 = checkEquipGroupTypeItem(0);
    iVar27 = *(int *)(iVar7 + DAT_0006ecd4);
    if (iVar22 != 0) {
      iVar22 = getPassiveSkillDetailDataIndex(0x58);
      iVar22 = iVar27 + iVar22 * 5;
      *(short *)(param_1 + 0x7c) =
           (short)(char)(((uVar31 & 0xff) * (uint)*(byte *)(iVar22 + 3) +
                         (uint)*(byte *)(iVar22 + 4)) * 0x1000000 >> 0x18) +
           *(short *)(param_1 + 0x7c);
    }
    iVar22 = getPassiveSkillDetailDataIndex(0x58);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * (char)uVar31 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(0);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(0);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x59);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    uVar31 = *(byte *)(iVar26 + 0x59) + uVar31;
    iVar22 = checkEquipGroupTypeItem(1);
    iVar27 = *(int *)(iVar7 + DAT_0006ecd4);
    if (iVar22 != 0) {
      iVar22 = getPassiveSkillDetailDataIndex(0x59);
      iVar22 = iVar27 + iVar22 * 5;
      *(short *)(param_1 + 0x7e) =
           (short)(char)(((uVar31 & 0xff) * (uint)*(byte *)(iVar22 + 3) +
                         (uint)*(byte *)(iVar22 + 4)) * 0x1000000 >> 0x18) +
           *(short *)(param_1 + 0x7e);
    }
    iVar22 = getPassiveSkillDetailDataIndex(0x59);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * (char)uVar31 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(1);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(1);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  bVar1 = *(byte *)(iVar36 + 0x5a);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(iVar26 + 0x5a);
    iVar22 = getPassiveSkillDetailDataIndex(0x5a);
    iVar22 = *(int *)(iVar7 + DAT_0006ecd4) + iVar22 * 5;
    cVar24 = *(char *)(iVar22 + 1) * (cVar24 + bVar1) + *(char *)(iVar22 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(2);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(2);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  bVar1 = *(byte *)(iVar36 + 0x5b);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(iVar26 + 0x5b) + bVar1;
    iVar22 = getPassiveSkillDetailDataIndex(0x5b);
    iVar27 = *(int *)(iVar7 + DAT_0006ecd4);
    iVar22 = iVar27 + iVar22 * 5;
    cVar2 = cVar24 * *(char *)(iVar22 + 3) + *(char *)(iVar22 + 4);
    iVar22 = getPassiveSkillDetailDataIndex(0x5b);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * cVar24 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(3);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      iVar11 = *(int *)(param_1 + 0x38);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar22 = __divsi3(iVar11 * ((int)cVar24 + (int)cVar2),100);
      *(int *)(param_1 + 0x38) = iVar11 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(3);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * ((int)cVar24 + (int)cVar2),100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x5c);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    uVar31 = *(byte *)(iVar26 + 0x5c) + uVar31;
    iVar22 = checkEquipGroupTypeItem(4);
    iVar27 = *(int *)(iVar7 + DAT_0006ecd4);
    if (iVar22 != 0) {
      iVar22 = getPassiveSkillDetailDataIndex(0x5c);
      iVar22 = iVar27 + iVar22 * 5;
      *(short *)(param_1 + 0x7c) =
           (short)(char)(((uVar31 & 0xff) * (uint)*(byte *)(iVar22 + 3) +
                         (uint)*(byte *)(iVar22 + 4)) * 0x1000000 >> 0x18) +
           *(short *)(param_1 + 0x7c);
    }
    iVar22 = getPassiveSkillDetailDataIndex(0x5c);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * (char)uVar31 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(4);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(4);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  bVar1 = *(byte *)(iVar36 + 0x5d);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(iVar26 + 0x5d);
    iVar22 = getPassiveSkillDetailDataIndex(0x5d);
    iVar22 = *(int *)(iVar7 + DAT_0006f0f4) + iVar22 * 5;
    cVar24 = *(char *)(iVar22 + 1) * (cVar24 + bVar1) + *(char *)(iVar22 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(5);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(5);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x5e);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    uVar31 = *(byte *)(iVar26 + 0x5e) + uVar31;
    iVar22 = checkEquipGroupTypeItem(6);
    iVar27 = *(int *)(iVar7 + DAT_0006f0f4);
    if (iVar22 != 0) {
      iVar22 = getPassiveSkillDetailDataIndex(0x5e);
      iVar22 = iVar27 + iVar22 * 5;
      *(short *)(param_1 + 0x7e) =
           (short)(char)(((uVar31 & 0xff) * (uint)*(byte *)(iVar22 + 3) +
                         (uint)*(byte *)(iVar22 + 4)) * 0x1000000 >> 0x18) +
           *(short *)(param_1 + 0x7e);
    }
    iVar22 = getPassiveSkillDetailDataIndex(0x5e);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * (char)uVar31 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(6);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(6);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x5f);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    uVar31 = *(byte *)(iVar26 + 0x5f) + uVar31;
    iVar22 = checkEquipGroupTypeItem(7);
    iVar27 = *(int *)(iVar7 + DAT_0006f0f4);
    if (iVar22 != 0) {
      iVar22 = getPassiveSkillDetailDataIndex(0x5f);
      iVar22 = iVar27 + iVar22 * 5;
      *(short *)(param_1 + 0x7e) =
           (short)(char)(((uVar31 & 0xff) * (uint)*(byte *)(iVar22 + 3) +
                         (uint)*(byte *)(iVar22 + 4)) * 0x1000000 >> 0x18) +
           *(short *)(param_1 + 0x7e);
    }
    iVar22 = getPassiveSkillDetailDataIndex(0x5f);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * (char)uVar31 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(7);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(7);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x60);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    uVar31 = *(byte *)(iVar26 + 0x60) + uVar31;
    iVar22 = checkEquipGroupTypeItem(8);
    iVar27 = *(int *)(iVar7 + DAT_0006f0f4);
    if (iVar22 != 0) {
      iVar22 = getPassiveSkillDetailDataIndex(0x60);
      iVar22 = iVar27 + iVar22 * 5;
      *psVar16 = (short)(char)(((uVar31 & 0xff) * (uint)*(byte *)(iVar22 + 3) +
                               (uint)*(byte *)(iVar22 + 4)) * 0x1000000 >> 0x18) + *psVar16;
    }
    iVar22 = getPassiveSkillDetailDataIndex(0x60);
    iVar27 = iVar27 + iVar22 * 5;
    cVar24 = *(char *)(iVar27 + 1) * (char)uVar31 + *(char *)(iVar27 + 2);
    iVar22 = checkRighthandEquipGroupTypeItem(8);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    iVar22 = checkLefthandEquipGroupTypeItem(8);
    if (iVar22 != 0) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x61);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(iVar26 + 0x61);
    iVar22 = getPassiveSkillDetailDataIndex(0x61);
    iVar22 = *(int *)(iVar7 + DAT_0006f0f4) + iVar22 * 5;
    sVar32 = *(short *)(param_1 + 0x70);
    sVar5 = __divsi3((int)sVar32 *
                     ((int)(((uint)*(byte *)(iVar22 + 1) * (bVar1 + uVar31 & 0xff) +
                            (uint)*(byte *)(iVar22 + 2)) * 0x1000000) >> 0x18),100);
    *(short *)(param_1 + 0x70) = sVar5 + sVar32;
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x42);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(iVar26 + 0x42);
    iVar22 = getPassiveSkillDetailDataIndex(0x42);
    iVar22 = *(int *)(iVar7 + DAT_0006f0f4) + iVar22 * 5;
    if (*pbVar29 == 3) {
      sVar32 = __divsi3((int)*(short *)(param_1 + 0x70) *
                        ((int)(((uint)*(byte *)(iVar22 + 1) * (bVar1 + uVar31) +
                               (uint)*(byte *)(iVar22 + 2)) * 0x1000000) >> 0x18),100);
      *(short *)(param_1 + 0x70) = sVar32;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x44);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(iVar26 + 0x44);
    iVar22 = getPassiveSkillDetailDataIndex(0x44);
    iVar22 = *(int *)(iVar7 + DAT_0006f0f4) + iVar22 * 5;
    if (*pbVar29 == 4) {
      uVar9 = __divsi3(((int)(((uint)*(byte *)(iVar22 + 1) * (bVar1 + uVar31) +
                              (uint)*(byte *)(iVar22 + 2)) * 0x1000000) >> 0x18) *
                       *(int *)(param_1 + 0x20),100);
      *(undefined4 *)(param_1 + 0x20) = uVar9;
    }
  }
  bVar1 = *(byte *)(iVar36 + 0x3f);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(iVar26 + 0x3f);
    iVar22 = getPassiveSkillDetailDataIndex(0x3f);
    iVar22 = *(int *)(iVar7 + DAT_0006f4a8) + iVar22 * 5;
    cVar24 = *(char *)(iVar22 + 1) * (cVar24 + bVar1) + *(char *)(iVar22 + 2);
    if ((-1 < psVar21[0x9f]) && (iStack_34 == 0)) {
      iVar27 = *(int *)(param_1 + 0x34);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x38);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar27 + iVar22;
    }
    if ((-1 < *(short *)(*(int *)(iVar7 + DAT_0006f4ac) + 0x1a8)) && (iStack_30 == 0)) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  bVar1 = *(byte *)(iVar36 + 0x40);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(iVar26 + 0x40);
    iVar22 = getPassiveSkillDetailDataIndex(0x40);
    iVar22 = *(int *)(iVar7 + DAT_0006f4a8) + iVar22 * 5;
    cVar24 = *(char *)(iVar22 + 1) * (cVar24 + bVar1) + *(char *)(iVar22 + 2);
    iVar22 = *(int *)(iVar7 + DAT_0006f4ac);
    if ((-1 < *(short *)(iVar22 + 0x13e)) && ((char)iStack_34 == '\x01')) {
      iVar11 = *(int *)(param_1 + 0x34);
      iVar27 = __divsi3(iVar11 * cVar24,100);
      *(int *)(param_1 + 0x34) = iVar11 + iVar27;
      iVar11 = *(int *)(param_1 + 0x38);
      iVar27 = __divsi3(iVar11 * cVar24,100);
      *(int *)(param_1 + 0x38) = iVar11 + iVar27;
    }
    if ((-1 < *(short *)(iVar22 + 0x1a8)) && ((char)iStack_30 == '\x01')) {
      iVar27 = *(int *)(param_1 + 0x3c);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x3c) = iVar27 + iVar22;
      iVar27 = *(int *)(param_1 + 0x40);
      iVar22 = __divsi3(iVar27 * cVar24,100);
      *(int *)(param_1 + 0x40) = iVar27 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x41);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(iVar26 + 0x41);
    iVar22 = getPassiveSkillDetailDataIndex(0x41);
    iVar22 = *(int *)(iVar7 + DAT_0006f4a8) + iVar22 * 5;
    if ((-1 < *(short *)(*(int *)(iVar7 + DAT_0006f4ac) + 0x13e)) && ((char)iStack_34 == '\x02')) {
      iVar40 = *(int *)(param_1 + 0x34);
      iVar27 = (int)(((bVar1 + uVar31) * (uint)*(byte *)(iVar22 + 1) + (uint)*(byte *)(iVar22 + 2))
                    * 0x1000000) >> 0x18;
      iVar22 = __divsi3(iVar40 * iVar27,100);
      iVar11 = *(int *)(param_1 + 0x38);
      *(int *)(param_1 + 0x34) = iVar40 + iVar22;
      iVar22 = __divsi3(iVar11 * iVar27,100);
      *(int *)(param_1 + 0x38) = iVar11 + iVar22;
    }
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x45);
  if ((uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) && ((char)iStack_30 == '\x03')) {
    bVar1 = *(byte *)(iVar26 + 0x45);
    iVar22 = getPassiveSkillDetailDataIndex(0x45);
    iVar22 = *(int *)(iVar7 + DAT_0006f4a8) + iVar22 * 5;
    sVar32 = *(short *)(param_1 + 0x70);
    sVar5 = __divsi3((int)sVar32 *
                     ((int)(((uint)*(byte *)(iVar22 + 1) * (bVar1 + uVar31 & 0xff) +
                            (uint)*(byte *)(iVar22 + 2)) * 0x1000000) >> 0x18),100);
    *(short *)(param_1 + 0x70) = sVar5 + sVar32;
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x46);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(iVar26 + 0x46);
    iVar22 = getPassiveSkillDetailDataIndex(0x46);
    iVar22 = *(int *)(iVar7 + DAT_0006f4a8) + iVar22 * 5;
    iVar27 = *(int *)(param_1 + 0x20);
    iVar22 = __divsi3(iVar27 * ((int)(((uint)*(byte *)(iVar22 + 1) * (bVar1 + uVar31 & 0xff) +
                                      (uint)*(byte *)(iVar22 + 2)) * 0x1000000) >> 0x18),100);
    *(int *)(param_1 + 0x20) = iVar27 + iVar22;
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x47);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(iVar26 + 0x47);
    iVar26 = getPassiveSkillDetailDataIndex(0x47);
    iVar26 = *(int *)(iVar7 + DAT_0006f4a8) + iVar26 * 5;
    iVar22 = *(int *)(param_1 + 0x28);
    iVar26 = __divsi3(iVar22 * ((int)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                                      (uint)*(byte *)(iVar26 + 2)) * 0x1000000) >> 0x18),100);
    *(int *)(param_1 + 0x28) = iVar22 + iVar26;
  }
  bVar1 = *(byte *)(iVar36 + 0x48);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(*(int *)(iVar7 + DAT_0006f4b0) + 0x48);
    iVar26 = getPassiveSkillDetailDataIndex(0x48);
    iVar26 = *(int *)(iVar7 + DAT_0006f4a8) + iVar26 * 5;
    *(char *)(param_1 + 0x2c) =
         *(char *)(param_1 + 0x2c) + *(char *)(iVar26 + 2) +
         *(char *)(iVar26 + 1) * (cVar24 + bVar1);
  }
  bVar1 = *(byte *)(iVar36 + 0x49);
  if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
    cVar24 = *(char *)(*(int *)(iVar7 + DAT_0006f4b0) + 0x49);
    iVar26 = getPassiveSkillDetailDataIndex(0x49);
    iVar26 = *(int *)(iVar7 + DAT_0006f4a8) + iVar26 * 5;
    *(char *)(param_1 + 0x2d) =
         *(char *)(param_1 + 0x2d) + *(char *)(iVar26 + 2) +
         *(char *)(iVar26 + 1) * (cVar24 + bVar1);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x4a);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f4b0) + 0x4a);
    iVar26 = getPassiveSkillDetailDataIndex(0x4a);
    iVar26 = *(int *)(iVar7 + DAT_0006f4a8) + iVar26 * 5;
    *(short *)(param_1 + 0x7c) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) +
         *(short *)(param_1 + 0x7c);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x4b);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f4b0) + 0x4b);
    iVar26 = getPassiveSkillDetailDataIndex(0x4b);
    iVar26 = *(int *)(iVar7 + DAT_0006f4a8) + iVar26 * 5;
    *(short *)(param_1 + 0x7e) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) +
         *(short *)(param_1 + 0x7e);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x50);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f68c) + 0x50);
    iVar26 = getPassiveSkillDetailDataIndex(0x50);
    iVar26 = *(int *)(iVar7 + DAT_0006f690) + iVar26 * 5;
    cVar24 = (char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                    (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18);
    *(short *)(param_1 + 100) = (short)cVar24 + *(short *)(param_1 + 100);
    *(short *)(param_1 + 0x66) = (short)cVar24 + *(short *)(param_1 + 0x66);
    *(short *)(param_1 + 0x68) = (short)cVar24 + *(short *)(param_1 + 0x68);
    *(short *)(param_1 + 0x6a) = (short)cVar24 + *(short *)(param_1 + 0x6a);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x4f);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f68c) + 0x4f);
    iVar26 = getPassiveSkillDetailDataIndex(0x4f);
    iVar26 = *(int *)(iVar7 + DAT_0006f690) + iVar26 * 5;
    **(short **)(iVar7 + DAT_0006f694) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) +
         **(short **)(iVar7 + DAT_0006f694);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x54);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f68c) + 0x54);
    iVar26 = getPassiveSkillDetailDataIndex(0x54);
    iVar26 = *(int *)(iVar7 + DAT_0006f690) + iVar26 * 5;
    *(short *)(param_1 + 0x66) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) +
         *(short *)(param_1 + 0x66);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x55);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f68c) + 0x55);
    iVar26 = getPassiveSkillDetailDataIndex(0x55);
    iVar26 = *(int *)(iVar7 + DAT_0006f690) + iVar26 * 5;
    *(short *)(param_1 + 100) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) + *(short *)(param_1 + 100)
    ;
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x56);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f68c) + 0x56);
    iVar26 = getPassiveSkillDetailDataIndex(0x56);
    iVar26 = *(int *)(iVar7 + DAT_0006f690) + iVar26 * 5;
    *(short *)(param_1 + 0x68) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) +
         *(short *)(param_1 + 0x68);
  }
  uVar31 = (uint)*(byte *)(iVar36 + 0x57);
  if (uVar31 != 0 && -1 < (int)(uVar31 * 0x1000000)) {
    bVar1 = *(byte *)(*(int *)(iVar7 + DAT_0006f68c) + 0x57);
    iVar26 = getPassiveSkillDetailDataIndex(0x57);
    iVar26 = *(int *)(iVar7 + DAT_0006f690) + iVar26 * 5;
    *(short *)(param_1 + 0x6a) =
         (short)(char)(((uint)*(byte *)(iVar26 + 1) * (bVar1 + uVar31 & 0xff) +
                       (uint)*(byte *)(iVar26 + 2)) * 0x1000000 >> 0x18) +
         *(short *)(param_1 + 0x6a);
  }
  psVar12 = *(short **)(iVar7 + DAT_0006f69c);
  if (**(char **)(iVar7 + DAT_0006f698) == '\x01') {
    sVar32 = __divsi3((int)**(short **)(iVar7 + DAT_0006f6a0),10);
    *(short *)(param_1 + 0x7c) = sVar32 + *(short *)(param_1 + 0x7c);
    *(short *)(param_1 + 0x7e) = *psVar12 / 2 + *(short *)(param_1 + 0x7e);
  }
  else {
    iVar26 = (int)**(short **)(iVar7 + DAT_0006f6a0);
    *(short *)(param_1 + 0x7c) =
         (short)((int)(((uint)(iVar26 >> 0x1f) >> 0x1d) + iVar26) >> 3) + *(short *)(param_1 + 0x7c)
    ;
    sVar32 = __divsi3((int)*psVar12,3);
    *(short *)(param_1 + 0x7e) = sVar32 + *(short *)(param_1 + 0x7e);
  }
  if (DAT_0006f858 < *(short *)(param_1 + 0x7e)) {
    *(short *)(param_1 + 0x7e) = (short)DAT_0006f858;
  }
  if (0x5f < *(short *)(param_1 + 0x7c)) {
    *(short *)(param_1 + 0x7c) = 0x5f;
  }
  if (*(int *)(param_1 + 0x34) < 0) {
    *(undefined4 *)(param_1 + 0x34) = 0;
  }
  if (*(int *)(param_1 + 0x38) < 0) {
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  if (*(int *)(param_1 + 0x3c) < 0) {
    *(undefined4 *)(param_1 + 0x3c) = 0;
  }
  if (*(int *)(param_1 + 0x40) < 0) {
    *(undefined4 *)(param_1 + 0x40) = 0;
  }
  if (*(int *)(param_1 + 0x44) < 0) {
    *(undefined4 *)(param_1 + 0x44) = 0;
  }
  if (*(int *)(param_1 + 0x48) < 0) {
    *(undefined4 *)(param_1 + 0x48) = 0;
  }
  if (*(int *)(param_1 + 0x4c) < 0) {
    *(undefined4 *)(param_1 + 0x4c) = 0;
  }
  if (*(int *)(param_1 + 0x50) < 0) {
    *(undefined4 *)(param_1 + 0x50) = 0;
  }
  if (*(int *)(param_1 + 0x54) < 0) {
    *(undefined4 *)(param_1 + 0x54) = 0;
  }
  if (*(int *)(param_1 + 0x58) < 0) {
    *(undefined4 *)(param_1 + 0x58) = 0;
  }
  if (*(int *)(param_1 + 0x5c) < 0) {
    *(undefined4 *)(param_1 + 0x5c) = 0;
  }
  if (*(int *)(param_1 + 0x60) < 0) {
    *(undefined4 *)(param_1 + 0x60) = 0;
  }
  sVar32 = *(short *)(param_1 + 100);
  sVar5 = 0;
  if ((sVar32 < 0) || (sVar5 = 300, 300 < sVar32)) {
    *(short *)(param_1 + 100) = sVar5;
  }
  sVar32 = *(short *)(param_1 + 0x66);
  sVar5 = 0;
  if ((sVar32 < 0) || (sVar5 = 300, 300 < sVar32)) {
    *(short *)(param_1 + 0x66) = sVar5;
  }
  sVar32 = *(short *)(param_1 + 0x68);
  sVar5 = 0;
  if ((sVar32 < 0) || (sVar5 = 300, 300 < sVar32)) {
    *(short *)(param_1 + 0x68) = sVar5;
  }
  sVar32 = *(short *)(param_1 + 0x6a);
  sVar5 = 0;
  if ((sVar32 < 0) || (sVar5 = 300, 300 < sVar32)) {
    *(short *)(param_1 + 0x6a) = sVar5;
  }
  if (*(short *)(param_1 + 0x70) < 0) {
    *(short *)(param_1 + 0x70) = 0;
  }
  if (**(int **)(iVar7 + DAT_0006f85c) < 0) {
    **(int **)(iVar7 + DAT_0006f85c) = 0;
  }
  if (**(int **)(iVar7 + DAT_0006f860) < 0) {
    **(int **)(iVar7 + DAT_0006f860) = 0;
  }
  if (**(short **)(iVar7 + DAT_0006f864) < 0) {
    **(short **)(iVar7 + DAT_0006f864) = 0;
  }
  if (**(short **)(iVar7 + DAT_0006f868) < 0) {
    **(short **)(iVar7 + DAT_0006f868) = 0;
  }
  if (**(short **)(iVar7 + DAT_0006f86c) < 0) {
    **(short **)(iVar7 + DAT_0006f86c) = 0;
  }
  if (**(short **)(iVar7 + DAT_0006f870) < 0) {
    **(short **)(iVar7 + DAT_0006f870) = 0;
  }
  if (*(int *)(param_1 + 0x20) < *(int *)(param_1 + 0x1c)) {
    *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x20);
  }
  if (*(int *)(param_1 + 0x28) < *(int *)(param_1 + 0x24)) {
    *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x28);
  }
  if (0x4b < *(short *)(param_1 + 0x80)) {
    *(short *)(param_1 + 0x80) = 0x4b;
  }
  return;
}

