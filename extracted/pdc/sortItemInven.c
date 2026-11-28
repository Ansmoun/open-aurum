// sortItemInven @ 00075a40

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00075a78) */
/* WARNING: Removing unreachable block (ram,0x00075a78) */

void sortItemInven(short *param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  short sVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  short *__src;
  short *__src_00;
  int local_98;
  int local_94;
  undefined1 auStack_88 [108];
  int local_1c;
  
  iVar7 = DAT_00075b60 + 0x75a52;
  piVar5 = *(int **)(iVar7 + DAT_00075b64);
  local_1c = *piVar5;
  memset(auStack_88,0,0x6a);
  if (param_4 == 3) {
    iVar6 = DAT_00075b74;
  }
  else {
    gatherOverlapItem(param_1,param_2);
    iVar6 = 0;
    switch(param_4) {
    case 0:
      iVar6 = DAT_00075b68;
      break;
    case 1:
      iVar6 = DAT_00075b6c;
      break;
    case 2:
      iVar6 = DAT_00075b70;
      break;
    default:
      goto switchD_00075a78_default;
    }
  }
  iVar6 = (int)**(char **)(iVar7 + iVar6);
switchD_00075a78_default:
  puVar2 = malloc(param_3 << 1);
  puVar3 = puVar2;
  for (iVar7 = 0; iVar7 < iVar6; iVar7 = iVar7 + 1) {
    *puVar3 = (short)iVar7;
    puVar3 = puVar3 + 1;
  }
  sVar4 = 1;
  __src_00 = param_1;
  for (local_98 = 0; local_98 < iVar6; local_98 = local_98 + 1) {
    iVar7 = (int)sVar4;
    __src = param_1 + iVar7 * 0x35;
    for (local_94 = 0; local_94 + iVar7 < iVar6; local_94 = local_94 + 1) {
      if (*__src < *__src_00) {
        memcpy(auStack_88,__src,0x6a);
        memcpy(__src,__src_00,0x6a);
        memcpy(__src_00,auStack_88,0x6a);
        uVar1 = puVar2[iVar7 + local_94];
        puVar2[iVar7 + local_94] = puVar2[local_98];
        puVar2[local_98] = uVar1;
      }
      __src = __src + 0x35;
    }
    __src_00 = __src_00 + 0x35;
    sVar4 = sVar4 + 1;
  }
  MC_knlFree(puVar2);
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

