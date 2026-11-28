// updateAllParticleObject @ 00077d14

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00077d58) */
/* WARNING: Removing unreachable block (ram,0x00077d58) */

void updateAllParticleObject(void)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  
  iVar3 = DAT_0007809c + 0x77d22;
  FUN_00078cc0();
  puVar2 = (uint *)**(undefined4 **)(iVar3 + DAT_000780a4);
  if (puVar2 == (uint *)0x0) {
    FUN_00078d68();
  }
  FUN_00078c94();
  uVar1 = *puVar2;
  if (0x11 < uVar1) {
    uVar1 = FUN_00078c90(uVar1,0x28);
  }
                    /* WARNING: Could not recover jumptable at 0x00077d58. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_00077d5c + (uint)*(ushort *)(&UNK_00077d5c + uVar1 * 2) * 2))();
  return;
}

