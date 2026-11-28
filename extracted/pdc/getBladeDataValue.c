// getBladeDataValue @ 0006809c

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000680d8) */
/* WARNING: Removing unreachable block (ram,0x000680d8) */

int getBladeDataValue(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = DAT_0006838c + 0x680a6;
  if (-1 < param_1) {
    iVar5 = (int)*(char *)(*(int *)(iVar7 + DAT_00068390) + param_1);
    if (0 < iVar5) {
      uVar1 = *(ushort *)
               (*(int *)(iVar7 + DAT_00068394) +
                (param_1 * 0x14 + (int)*(char *)(*(int *)(iVar7 + DAT_00068390) + param_1) + -1) *
                0x10 + 0xe);
      uVar6 = (uint)uVar1;
      switch(param_2) {
      case 0:
        iVar5 = *(int *)(iVar7 + DAT_00068398);
        cVar4 = '\0';
        if (*(char *)(param_1 * 3 + iVar5) == '\0') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_0006839c));
        }
        if (*(char *)(iVar5 + param_1 * 3 + 1) == '\0') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar5 + param_1 * 3 + 2) == '\0') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 2);
        }
        return (short)uVar1 * 10 + 700 + cVar4 * 400;
      case 1:
        iVar5 = *(int *)(iVar7 + DAT_00068398);
        cVar4 = '\0';
        if (*(char *)(param_1 * 3 + iVar5) == '\x01') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_0006839c));
        }
        if (*(char *)(iVar5 + param_1 * 3 + 1) == '\x01') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar5 + param_1 * 3 + 2) == '\x01') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 2);
        }
        return (int)cVar4;
      case 2:
        iVar5 = *(int *)(iVar7 + DAT_00068398);
        cVar4 = '\0';
        if (*(char *)(param_1 * 3 + iVar5) == '\x02') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_0006839c));
        }
        if (*(char *)(iVar5 + param_1 * 3 + 1) == '\x02') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar5 + param_1 * 3 + 2) == '\x02') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 2);
        }
        return cVar4 + 1;
      case 3:
        iVar5 = *(int *)(iVar7 + DAT_00068398);
        cVar4 = '\0';
        if (*(char *)(param_1 * 3 + iVar5) == '\x03') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_0006839c));
        }
        if (*(char *)(iVar5 + param_1 * 3 + 1) == '\x03') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar5 + param_1 * 3 + 2) == '\x03') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 2);
        }
        iVar5 = (int)(((int)cVar4 + uVar6) * 0x10000) >> 0x10;
        iVar7 = __divsi3(iVar5 * 0x1b,10,cVar4,uVar6,param_4);
        sVar2 = __divsi3(iVar5,0x1e);
        sVar3 = __divsi3(iVar5,5);
        iVar7 = __divsi3((iVar7 + (int)sVar2 * (int)sVar3 + iVar5 * 3) * 0x12 + 0x168,10);
        iVar5 = __divsi3(iVar7 * 0x1e,100);
        return iVar7 + iVar5;
      case 4:
        iVar5 = getBladeDataValue((int)**(char **)(iVar7 + DAT_000683a0),3);
        iVar5 = __divsi3(iVar5 << 2,10);
        cVar4 = '\0';
        iVar8 = *(int *)(iVar7 + DAT_00068398);
        if (*(char *)(param_1 * 3 + iVar8) == '\x04') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_0006839c));
        }
        if (*(char *)(iVar8 + param_1 * 3 + 1) == '\x04') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar8 + param_1 * 3 + 2) == '\x04') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 2);
        }
        return iVar5 + 5 + cVar4 * 5;
      case 5:
        iVar5 = *(int *)(iVar7 + DAT_00068398);
        cVar4 = '\0';
        if (*(char *)(param_1 * 3 + iVar5) == '\x05') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_0006839c));
        }
        if (*(char *)(iVar5 + param_1 * 3 + 1) == '\x05') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar5 + param_1 * 3 + 2) == '\x05') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_0006839c) + param_1 * 3 + 2);
        }
        iVar7 = (int)(((int)cVar4 + uVar6) * 0x10000) >> 0x10;
        iVar5 = iVar7 + 2;
        iVar7 = __divsi3(iVar5 * (iVar7 * 0x12 + 0x24),10,(int)cVar4,iVar5,param_4);
        return iVar7 + 100;
      case 6:
        goto switchD_000680d8_caseD_6;
      case 7:
        cVar4 = '\0';
        iVar5 = *(int *)(iVar7 + DAT_000684c4);
        if (*(char *)(param_1 * 3 + iVar5) == '\a') {
          cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_000684c8));
        }
        if (*(char *)(iVar5 + param_1 * 3 + 1) == '\a') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_000684c8) + param_1 * 3 + 1);
        }
        if (*(char *)(iVar5 + param_1 * 3 + 2) == '\a') {
          cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_000684c8) + param_1 * 3 + 2);
        }
        iVar7 = (int)*(short *)(*(int *)(iVar7 + DAT_000684bc) +
                                *(short *)(*(int *)(iVar7 + DAT_000684c0) + param_1 * 10 + 2) * 0x1a
                               + 6) + (int)cVar4;
        if (iVar7 < 0x10) {
          return iVar7;
        }
        return 0xf;
      case 8:
        return (int)*(short *)(*(int *)(iVar7 + DAT_000684c0) + param_1 * 10 + 4) +
               (iVar5 + -1) * 0xf;
      case 9:
        return (int)(short)uVar1;
      default:
        return 0;
      }
    }
  }
  return -1;
switchD_000680d8_caseD_6:
  cVar4 = '\0';
  iVar5 = *(int *)(iVar7 + DAT_000684c4);
  if (*(char *)(param_1 * 3 + iVar5) == '\x06') {
    cVar4 = *(char *)(param_1 * 3 + *(int *)(iVar7 + DAT_000684c8));
  }
  if (*(char *)(iVar5 + param_1 * 3 + 1) == '\x06') {
    cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_000684c8) + param_1 * 3 + 1);
  }
  if (*(char *)(iVar5 + param_1 * 3 + 2) == '\x06') {
    cVar4 = cVar4 + *(char *)(*(int *)(iVar7 + DAT_000684c8) + param_1 * 3 + 2);
  }
  iVar7 = (int)*(short *)(*(int *)(iVar7 + DAT_000684bc) +
                          *(short *)(*(int *)(iVar7 + DAT_000684c0) + param_1 * 10 + 2) * 0x1a + 4)
          + cVar4 * 10;
  if (iVar7 < 0xc9) {
    return iVar7;
  }
  return 200;
}

