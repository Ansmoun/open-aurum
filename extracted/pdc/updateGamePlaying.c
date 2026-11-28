// updateGamePlaying @ 00065718

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00065730) */
/* WARNING: Removing unreachable block (ram,0x00065730) */

void updateGamePlaying(void)

{
  uint uVar1;
  
  uVar1 = (uint)**(char **)(DAT_0006597c + 0x65724 + DAT_00065980);
  if (uVar1 < 7) {
                    /* WARNING: Could not recover jumptable at 0x00065730. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_00065730::switchdataD_00065734 +
              (&switchD_00065730::switchdataD_00065734)[uVar1]))();
    return;
  }
  return;
}

