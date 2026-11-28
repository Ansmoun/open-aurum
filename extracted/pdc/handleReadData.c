// handleReadData @ 00031360

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000313e4) */
/* WARNING: Removing unreachable block (ram,0x000313e4) */

void handleReadData(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar1 = getNetworkStruct();
  iVar2 = iVar1;
  if (*(int *)(iVar1 + 0x810) <= DAT_000316c4) {
    iVar2 = FUN_0003250c();
  }
  iVar2 = iVar2 + 0x410;
  iVar3 = UTIL_ByteToInt(iVar2,0);
  iVar4 = UTIL_ByteToInt(iVar2,4);
  UTIL_ByteToInt(iVar2,8);
  iVar2 = UTIL_ByteToInt(iVar2,0xc);
  if (((-1 < *(int *)(iVar1 + 4)) && (*(int *)(iVar1 + 4) == iVar3)) &&
     (*(int *)(iVar1 + 8) == iVar4)) {
    if (*(int *)(iVar1 + 0xc) == iVar2) {
      FUN_0003250c();
    }
  }
  uVar5 = iVar3 - 1;
  if (0xe < uVar5) {
    uVar5 = FUN_000324c4();
  }
                    /* WARNING: Could not recover jumptable at 0x000313e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_000313e8 + (uint)*(ushort *)(&UNK_000313e8 + uVar5 * 2) * 2))();
  return;
}

