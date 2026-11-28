// handlePressButton @ 0004477c

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000447a8) */
/* WARNING: Removing unreachable block (ram,0x000447a8) */

void handlePressButton(uint param_1)

{
  if (0x12 < param_1) {
    FUN_00045002();
  }
                    /* WARNING: Could not recover jumptable at 0x000447a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_000447ac + (uint)*(ushort *)(&UNK_000447ac + param_1 * 2) * 2))();
  return;
}

