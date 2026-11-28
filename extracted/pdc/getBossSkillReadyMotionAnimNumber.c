// getBossSkillReadyMotionAnimNumber @ 0006c0bc

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006c0e2) */
/* WARNING: Removing unreachable block (ram,0x0006c0e2) */

int getBossSkillReadyMotionAnimNumber
              (int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_0006c14c + 0x6c0c8;
  iVar1 = getBossDataValue(param_1,**(int **)(iVar3 + DAT_0006c150) * 3 + 8,param_3,
                           **(int **)(iVar3 + DAT_0006c150),param_4);
  switch(*(undefined2 *)(param_1 + 2)) {
  case 0x6f:
    iVar4 = *(int *)(iVar3 + DAT_0006c154);
    iVar2 = DAT_0006c158;
    break;
  case 0x70:
    iVar4 = *(int *)(iVar3 + DAT_0006c15c);
    iVar2 = DAT_0006c160;
    break;
  case 0x71:
    iVar4 = *(int *)(iVar3 + DAT_0006c164);
    __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + DAT_0006c168) + iVar1));
    iVar2 = iVar1 << 2;
    iVar3 = extraout_r1;
    goto LAB_0006c140;
  case 0x72:
    iVar4 = *(int *)(iVar3 + DAT_0006c16c);
    __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + DAT_0006c170) + iVar1));
    iVar2 = 10;
    iVar3 = extraout_r1_00;
    goto LAB_0006c13e;
  case 0x73:
    iVar4 = *(int *)(iVar3 + DAT_0006c17c);
    iVar2 = DAT_0006c180;
    break;
  case 0x74:
    iVar4 = *(int *)(iVar3 + DAT_0006c174);
    iVar2 = DAT_0006c178;
    break;
  default:
    return -1;
  }
  __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + iVar2) + iVar1));
  iVar2 = 0x14;
  iVar3 = extraout_r1_01;
LAB_0006c13e:
  iVar2 = iVar2 * iVar1;
LAB_0006c140:
  return (int)*(char *)(iVar2 + iVar3 + iVar4);
}

