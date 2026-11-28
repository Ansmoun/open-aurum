// handleForge @ 00051d30

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00051d46) */
/* WARNING: Removing unreachable block (ram,0x00051d46) */

undefined8 handleForge(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined8 uVar2;
  
  uVar1 = (uint)**(char **)(DAT_00051f44 + 0x51d3c + DAT_00051f48);
  if (uVar1 < 6) {
                    /* WARNING: Could not recover jumptable at 0x00051d46. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*(code *)(&switchD_00051d46::switchdataD_00051d4a +
                      (&switchD_00051d46::switchdataD_00051d4a)[uVar1]))();
    return uVar2;
  }
  return CONCAT44(param_2,param_1);
}

