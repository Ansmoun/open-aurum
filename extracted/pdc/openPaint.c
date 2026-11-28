// openPaint @ 00050ccc

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00050cfa) */
/* WARNING: Removing unreachable block (ram,0x00050cfa) */

void openPaint(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  getPopupType();
  iVar3 = DAT_00050fb8 + 0x50cde;
  uVar2 = **(uint **)(iVar3 + DAT_00050fbc);
  if (uVar2 < 0x18) {
    if ((1 << (uVar2 & 0xff) & DAT_00050fc0) != 0) {
      drawMainMenuBG();
    }
  }
  if (uVar2 - 1 < 0x18) {
                    /* WARNING: Could not recover jumptable at 0x00050cfa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_00050cfa::switchdataD_00050cfe +
              (&switchD_00050cfa::switchdataD_00050cfe)[uVar2 - 1]))();
    return;
  }
  piVar1 = *(int **)(iVar3 + DAT_00051094);
  *piVar1 = *piVar1 + 1;
  return;
}

