// gameMenuPaint @ 000520b8

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000520d6) */
/* WARNING: Removing unreachable block (ram,0x000520d6) */

void gameMenuPaint(void)

{
  uint uVar1;
  
  getPopupType();
  uVar1 = (uint)**(char **)(DAT_000523d4 + 0x520ca + DAT_000523d8);
  if (0x25 < uVar1) {
    uVar1 = FUN_0005349c();
  }
                    /* WARNING: Could not recover jumptable at 0x000520d6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_000520da + (uint)*(ushort *)(&UNK_000520da + uVar1 * 2) * 2))();
  return;
}

