// runResult @ 000362ec

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00036358) */
/* WARNING: Removing unreachable block (ram,0x00036358) */

void runResult(undefined4 param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = *(int *)(DAT_000365e8 + 0x362fa + DAT_000365ec);
  uVar1 = *(ushort *)(iVar3 + param_2 * 0x100 + 0xc);
  FUN_00037596();
  uVar2 = (int)*(short *)(iVar3 + ((short)(uVar1 & (short)~((short)uVar1 >> 0xf) >> 0xf) * 10 + 0x10
                                  + param_2 * 0x80) * 2 + -0xe) - 3;
  if (0x1e < uVar2) {
    uVar2 = FUN_00037582();
  }
                    /* WARNING: Could not recover jumptable at 0x00036358. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_0003635c + (uint)*(ushort *)(&UNK_0003635c + uVar2 * 2) * 2))();
  return;
}

