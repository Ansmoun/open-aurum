// setEventPopup @ 0005af8c

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005afb4) */
/* WARNING: Removing unreachable block (ram,0x0005afb4) */

void setEventPopup(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  char *param3;
  char *pcVar2;
  undefined4 uVar3;
  int iVar4;
  char *__s;
  int *piVar5;
  int iVar6;
  undefined4 uVar7;
  char acStack_9c [128];
  int local_1c;
  
  iVar6 = DAT_0005b258 + 0x5af98;
  piVar5 = *(int **)(iVar6 + DAT_0005b25c);
  local_1c = *piVar5;
  memset(acStack_9c,0,0x80);
  uVar3 = DAT_0005b26c;
  switch(param_1) {
  case 0:
    iVar4 = param_2 * 0x31 + *(int *)(iVar6 + DAT_0005b260);
    if (*(char *)(*(int *)(iVar6 + DAT_0005b264) + param_2) == '\0') {
      uVar3 = DAT_0005b268;
    }
    __s = (char *)(param_2 * 0xff + *(int *)(iVar6 + DAT_0005b270));
    goto LAB_0005b030;
  case 1:
    play(0x1d,0);
    iVar4 = param_2 * 0x31 + *(int *)(iVar6 + DAT_0005b260);
    if (*(char *)(*(int *)(iVar6 + DAT_0005b264) + param_2) == '\0') {
      uVar3 = DAT_0005b268;
    }
    else {
      uVar3 = DAT_0005b26c;
    }
    __s = *(char **)(iVar6 + DAT_0005b274);
LAB_0005b030:
    uVar7 = 2;
    goto LAB_0005b240;
  case 2:
    sprintf(acStack_9c,(char *)(DAT_0005b278 + 0x5b044),param_2);
    iVar6 = 2000;
    iVar4 = DAT_0005b27c + 0x5b052;
    uVar7 = 3;
    goto LAB_0005b0a6;
  case 3:
    uVar1 = getItemStrColor((int)*(char *)(*(int *)(iVar6 + DAT_0005b280) + param_2 * 9 + 1));
    __s = (char *)(param_2 * 0x2d + *(int *)(iVar6 + DAT_0005b284));
    iVar6 = (int)(short)param_2;
    uVar7 = 3;
    iVar4 = DAT_0005b288 + 0x5b080;
    uVar3 = DAT_0005b28c;
    goto LAB_0005b242;
  case 4:
    memset(acStack_9c,0,0x80);
    sprintf(acStack_9c,(char *)(DAT_0005b290 + 0x5b098),param_2);
    iVar6 = -1;
    iVar4 = DAT_0005b294 + 0x5b0a6;
    uVar7 = 2;
LAB_0005b0a6:
    __s = acStack_9c;
    uVar3 = DAT_0005b28c;
    uVar1 = DAT_0005b298;
    goto LAB_0005b242;
  case 5:
    __s = (char *)(DAT_0005b29c + 0x5b0bc);
    goto LAB_0005b0f2;
  case 6:
    iVar4 = DAT_0005b2a0 + 0x5b0c8;
    goto LAB_0005b0d2;
  default:
    goto switchD_0005afb4_caseD_7;
  case 8:
    iVar4 = DAT_0005b2b4 + 0x5b100;
    __s = (char *)(DAT_0005b2b8 + 0x5b104);
    goto LAB_0005b110;
  case 9:
    iVar4 = DAT_0005b2bc + 0x5b10e;
    __s = (char *)(DAT_0005b2c0 + 0x5b112);
LAB_0005b110:
    uVar3 = 0xffffffff;
    uVar7 = 1;
    goto LAB_0005b240;
  case 0xc:
    iVar4 = DAT_0005b2a4 + 0x5b0ce;
    goto LAB_0005b0d2;
  case 0xd:
    iVar4 = DAT_0005b2a8 + 0x5b0d4;
LAB_0005b0d2:
    pcVar2 = (char *)getLocalizedString(iVar4);
    __s = *(char **)(iVar6 + DAT_0005b2ac);
    sprintf(__s,pcVar2,param_2);
LAB_0005b0f2:
    uVar7 = 1;
    iVar6 = -1;
    iVar4 = 0;
    uVar3 = 0xffffffff;
    uVar1 = DAT_0005b2b0;
    goto LAB_0005b242;
  case 0xe:
    setPopupInfo(param_2 * 0x1b + *(int *)(iVar6 + DAT_0005b2c4),DAT_0005b26c,
                 param_2 * 0x137 + *(int *)(iVar6 + DAT_0005b2c8),DAT_0005b28c,0xffffffff,0x17);
    putEvent(*(undefined4 *)(iVar6 + DAT_0005b2cc),2,0x18,0x1c,param_2);
    goto switchD_0005afb4_caseD_7;
  case 0xf:
    __s = (char *)(param_2 * 0x29 + *(int *)(iVar6 + DAT_0005b2d0));
    iVar4 = DAT_0005b2d4 + 0x5b172;
    uVar7 = 2;
    goto LAB_0005b240;
  case 0x10:
    pcVar2 = (char *)getLocalizedString(DAT_0005b2d8 + 0x5b17a);
    param3 = (char *)getLocalizedString(*(short *)(param_2 * 0xe + *(int *)(iVar6 + DAT_0005b2dc)) *
                                        0x2d + *(int *)(iVar6 + DAT_0005b284));
    __s = *(char **)(iVar6 + DAT_0005b2ac);
    sprintf(__s,(char *)(DAT_0005b2e0 + 0x5b1a2),pcVar2,param3);
    iVar4 = DAT_0005b2e4 + 0x5b1b6;
    uVar7 = 2;
    uVar3 = DAT_0005b26c;
    goto LAB_0005b222;
  case 0x11:
    __s = (char *)(DAT_0005b2e8 + 0x5b1c4);
    break;
  case 0x12:
    __s = (char *)(DAT_0005b2ec + 0x5b1ce);
    break;
  case 0x13:
    pcVar2 = (char *)getLocalizedString(DAT_0005b2f0 + 0x5b1d4);
    uVar3 = getLocalizedString(*(short *)(*(int *)(iVar6 + DAT_0005b2fc) +
                                          (**(char **)(iVar6 + DAT_0005b2f4) * 0x14 +
                                           (int)*(char *)(*(int *)(iVar6 + DAT_0005b2f8) +
                                                         (int)**(char **)(iVar6 + DAT_0005b2f4)) +
                                          -1) * 0x10 + 6) * 0x40 + *(int *)(iVar6 + DAT_0005b300));
    __s = *(char **)(iVar6 + DAT_0005b2ac);
    sprintf(__s,pcVar2,uVar3);
    uVar7 = 1;
    iVar4 = 0;
    uVar3 = 0xffffffff;
LAB_0005b222:
    goto LAB_0005b240;
  case 0x14:
    __s = (char *)(DAT_0005b304 + 0x5b230);
    break;
  case 0x15:
    __s = (char *)(DAT_0005b308 + 0x5b23a);
  }
  uVar7 = 1;
  iVar4 = 0;
  uVar3 = 0xffffffff;
LAB_0005b240:
  iVar6 = -1;
  uVar1 = DAT_0005b28c;
LAB_0005b242:
  setPopupInfo(iVar4,uVar3,__s,uVar1,iVar6,uVar7);
switchD_0005afb4_caseD_7:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

