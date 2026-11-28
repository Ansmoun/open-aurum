// addHit @ 0006afa4

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006afdc) */
/* WARNING: Removing unreachable block (ram,0x0006afdc) */

void addHit(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = DAT_0006b048 + 0x6afb0;
  sVar1 = **(short **)(iVar4 + DAT_0006b04c);
  **(short **)(iVar4 + DAT_0006b04c) = sVar1 + 1;
  **(undefined1 **)(iVar4 + DAT_0006b050) = 6;
  iVar2 = (int)*(short *)(*(int *)(iVar4 + DAT_0006b054) + 0x13e);
  if ((-1 < iVar2) &&
     (uVar3 = (uint)*(char *)(iVar2 * 9 + *(int *)(iVar4 + DAT_0006b058)), uVar3 < 5)) {
                    /* WARNING: Could not recover jumptable at 0x0006afdc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_0006afdc::switchdataD_0006afe0 +
              (uint)(&switchD_0006afdc::switchdataD_0006afe0)[uVar3] * 2))();
    return;
  }
  **(short **)(iVar4 + DAT_0006b05c) = sVar1;
  iVar2 = (short)(sVar1 + 1) + -1;
  iVar5 = **(char **)(iVar4 + DAT_0006b060) * 4;
  if ((*(int *)(iVar5 + *(int *)(iVar4 + DAT_0006b064)) < iVar2) &&
     (*(int *)(iVar5 + *(int *)(iVar4 + DAT_0006b064)) = iVar2, 1 < iVar2)) {
    **(undefined1 **)(iVar4 + DAT_0006b068) = 0xf;
  }
  if (0 < sVar1) {
    **(undefined1 **)(iVar4 + DAT_0006b06c) = 10;
    if (**(int **)(iVar4 + DAT_0006b070) != **(int **)(iVar4 + DAT_0006b074)) {
      **(int **)(iVar4 + DAT_0006b070) = **(int **)(iVar4 + DAT_0006b074);
    }
  }
  return;
}

