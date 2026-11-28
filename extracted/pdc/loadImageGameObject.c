// loadImageGameObject @ 00055d4c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00055dc6) */
/* WARNING: Removing unreachable block (ram,0x00055dc6) */

void loadImageGameObject(int *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  char acStack_3c [32];
  int local_1c;
  
  piVar7 = *(int **)(DAT_00055e08 + 0x55d58);
  local_1c = *piVar7;
  if (param_1[1] != 0) goto LAB_00055df6;
  memset(acStack_3c,0,0x20);
  iVar5 = DAT_00055e10;
  sprintf(acStack_3c,(char *)(DAT_00055e0c + 0x55d76),*param_1);
  iVar5 = *(int *)(iVar5 + 0x55d80);
  if (*(char *)(*param_1 * 5 + iVar5) < '\x01') goto LAB_00055df6;
  createImage(param_1 + 1,acStack_3c);
  MC_grpGetImageProperty(param_1[1],0);
  iVar2 = MC_grpGetImageProperty(param_1[1],1);
  iVar3 = iVar5 + *param_1 * 5;
  cVar1 = *(char *)(iVar3 + 3);
  iVar5 = (int)*(char *)(*param_1 * 5 + iVar5);
  uVar4 = iVar5 - 1;
  uVar6 = 0;
  switch(iVar5) {
  case 1:
    break;
  case 2:
  case 3:
  case 4:
    uVar4 = iVar5 - 2;
    break;
  case 5:
    uVar4 = iVar5 - 4;
    break;
  case 6:
    uVar4 = iVar5 - 6;
    break;
  default:
    goto switchD_00055dc6_default;
  }
  uVar6 = uVar4 & (int)~uVar4 >> 0x1f;
switchD_00055dc6_default:
  param_1[2] = ((int)uVar6 >> 1) * 0x12 + (int)*(char *)(iVar3 + 2);
  param_1[3] = (cVar1 - iVar2) + 0x12;
LAB_00055df6:
  if (local_1c != *piVar7) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

