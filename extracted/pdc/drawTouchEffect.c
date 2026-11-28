// drawTouchEffect @ 00032e6c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00032e8e) */
/* WARNING: Removing unreachable block (ram,0x00032e8e) */

undefined8 drawTouchEffect(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined8 uVar2;
  
  if (**(int **)(DAT_00032eb8 + 0x32e74) != 4) {
    iVar1 = *(int *)(*(int *)(DAT_00032ebc + 0x32e80) + 0x14);
    if (iVar1 - 1U < 4) {
                    /* WARNING: Could not recover jumptable at 0x00032e8e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar2 = (*(code *)(&switchD_00032e8e::switchdataD_00032e92 +
                        (uint)*(byte *)(iVar1 + 0x32e91) * 2))();
      return uVar2;
    }
  }
  return CONCAT44(param_2,param_1);
}

