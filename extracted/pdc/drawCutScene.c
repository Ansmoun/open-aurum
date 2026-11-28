// drawCutScene @ 00058154

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000581aa) */
/* WARNING: Removing unreachable block (ram,0x000581aa) */

void drawCutScene(void)

{
  char cVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  short extraout_r2;
  short sVar6;
  int iVar7;
  short *psVar8;
  
  iVar7 = DAT_00058434 + 0x58160;
  sVar6 = 0;
  if (**(short **)(iVar7 + DAT_00058438) != 0) {
    if (**(short **)(iVar7 + DAT_00058438) != 1) {
      FUN_00058c2e();
    }
    FUN_00058a88();
    sVar6 = extraout_r2;
  }
  iVar3 = DAT_00058440;
  psVar8 = *(short **)(iVar7 + DAT_0005843c);
  sVar2 = *psVar8;
  *psVar8 = sVar2 + 1;
  pcVar5 = *(char **)(iVar7 + iVar3);
  if (0x1e < (short)(sVar2 + 1)) {
    cVar1 = *pcVar5;
    *psVar8 = sVar6;
    *pcVar5 = cVar1 + '\x01';
  }
  uVar4 = (uint)*pcVar5;
  if (6 < uVar4) {
    uVar4 = FUN_00058c2e();
  }
                    /* WARNING: Could not recover jumptable at 0x000581aa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_000581ae + (uint)*(ushort *)(&UNK_000581ae + uVar4 * 2) * 2))();
  return;
}

