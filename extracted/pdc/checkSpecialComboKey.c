// checkSpecialComboKey @ 0005b87c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005b8a4) */
/* WARNING: Removing unreachable block (ram,0x0005b8a4) */

void checkSpecialComboKey(void)

{
  uint uVar1;
  
  uVar1 = (uint)**(char **)(DAT_0005b944 + 0x5b886 + DAT_0005b94c);
  if ((((int)uVar1 < 0) ||
      (*(byte *)(*(int *)(DAT_0005b944 + 0x5b886 + DAT_0005b950) + uVar1) < 0x80)) || (4 < uVar1)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0005b8a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&switchD_0005b8a4::switchdataD_0005b8a8 +
            (uint)(&switchD_0005b8a4::switchdataD_0005b8a8)[uVar1] * 2))();
  return;
}

