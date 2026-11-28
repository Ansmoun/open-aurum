// gamePlayingPaint @ 00065f80

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00065fba) */
/* WARNING: Removing unreachable block (ram,0x00065fba) */

void gamePlayingPaint(void)

{
  byte bVar1;
  
  getScreenEffect();
  bVar1 = **(byte **)(DAT_0006625c + 0x65f92 + DAT_00066260);
  if ((bVar1 < 0x12) && ((1 << (uint)bVar1 & DAT_00066264) != 0)) {
    drawMap(*(undefined4 *)(DAT_0006625c + 0x65f92 + DAT_00066268));
  }
  if (0x11 < (uint)(int)(char)bVar1) {
    FUN_000668f8();
  }
                    /* WARNING: Could not recover jumptable at 0x00065fba. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_00065fbe + (uint)*(ushort *)(&UNK_00065fbe + (char)bVar1 * 2) * 2))();
  return;
}

