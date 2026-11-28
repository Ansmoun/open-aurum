// changeInGameMenu @ 0003cbb0

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003cbcc) */
/* WARNING: Removing unreachable block (ram,0x0003cbcc) */

void changeInGameMenu(uint param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  
  puVar3 = *(undefined1 **)(DAT_0003ce98 + 0x3cbbc + DAT_0003ce9c);
  puVar2 = *(undefined1 **)(DAT_0003ce98 + 0x3cbbc + DAT_0003cea0);
  uVar1 = *puVar3;
  *puVar3 = (char)param_1;
  *puVar2 = uVar1;
  if (0x25 < param_1) {
    param_1 = FUN_0003d658();
  }
                    /* WARNING: Could not recover jumptable at 0x0003cbcc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_0003cbd0 + (uint)*(ushort *)(&UNK_0003cbd0 + param_1 * 2) * 2))();
  return;
}

