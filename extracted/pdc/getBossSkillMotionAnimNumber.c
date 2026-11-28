// getBossSkillMotionAnimNumber @ 0006c184

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006c1aa) */
/* WARNING: Removing unreachable block (ram,0x0006c1aa) */

int getBossSkillMotionAnimNumber
              (int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int extraout_r1_02;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_0006c220 + 0x6c190;
  iVar1 = getBossDataValue(param_1,**(int **)(iVar3 + DAT_0006c224) * 3 + 9,param_3,
                           **(int **)(iVar3 + DAT_0006c224),param_4);
  switch(*(undefined2 *)(param_1 + 2)) {
  case 0x6f:
    iVar4 = *(int *)(iVar3 + DAT_0006c228);
    iVar2 = DAT_0006c22c;
    break;
  case 0x70:
    iVar4 = *(int *)(iVar3 + DAT_0006c230);
    iVar2 = DAT_0006c234;
    goto LAB_0006c1de;
  case 0x71:
    iVar4 = *(int *)(iVar3 + DAT_0006c238);
    __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + DAT_0006c23c) + iVar1));
    iVar2 = iVar1 << 2;
    iVar3 = extraout_r1;
    goto LAB_0006c214;
  case 0x72:
    iVar4 = *(int *)(iVar3 + DAT_0006c240);
    iVar2 = DAT_0006c244;
LAB_0006c1de:
    __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + iVar2) + iVar1));
    iVar2 = 10;
    iVar3 = extraout_r1_00;
    goto LAB_0006c212;
  case 0x73:
    iVar4 = *(int *)(iVar3 + DAT_0006c250);
    __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + DAT_0006c254) + iVar1));
    iVar2 = 0xe;
    iVar3 = extraout_r1_02;
    goto LAB_0006c212;
  case 0x74:
    iVar4 = *(int *)(iVar3 + DAT_0006c248);
    iVar2 = DAT_0006c24c;
    break;
  default:
    return -1;
  }
  __aeabi_idivmod(param_2,(int)*(char *)(*(int *)(iVar3 + iVar2) + iVar1));
  iVar2 = 0x1e;
  iVar3 = extraout_r1_01;
LAB_0006c212:
  iVar2 = iVar2 * iVar1;
LAB_0006c214:
  return (int)*(char *)(iVar2 + iVar3 + iVar4);
}

