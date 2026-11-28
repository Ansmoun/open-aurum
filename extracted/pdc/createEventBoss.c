// createEventBoss @ 0006bf4c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006bf5e) */
/* WARNING: Removing unreachable block (ram,0x0006bf5e) */

undefined8 createEventBoss(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  undefined8 uVar5;
  int local_20;
  
  if ((uint)(int)**(char **)(DAT_0006c04c + 0x6bf58) < 7) {
                    /* WARNING: Could not recover jumptable at 0x0006bf5e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar5 = (*(code *)(&switchD_0006bf5e::switchdataD_0006bf62 +
                      (uint)(&switchD_0006bf5e::switchdataD_0006bf62)
                            [**(char **)(DAT_0006c04c + 0x6bf58)] * 2))();
    return uVar5;
  }
  sVar4 = 0;
  iVar2 = *(int *)(DAT_0006c050 + 0x6bfc8);
  iVar3 = iVar2;
  local_20 = param_1;
  do {
    if ((int)*(char *)(iVar2 + DAT_0006c058) <= (int)sVar4) {
      setAllUnitPosition(iVar2);
      setCamera(iVar2,2,0xffffffff,(int)*(char *)**(undefined4 **)(DAT_0006c060 + 0x6c022));
      updateCamera(iVar2);
      **(undefined1 **)(DAT_0006c064 + 0x6c042) = uRam00000000;
      setBossGuardOff(0);
      return CONCAT44(param_2,local_20);
    }
    iVar1 = 0;
    local_20 = (int)*(char *)(iVar2 + DAT_0006c05c);
    do {
      if (local_20 <= (short)iVar1) goto LAB_0006bff2;
      iVar1 = iVar1 + 1;
    } while (*(short *)(iVar3 + iVar1 * 2 + DAT_0006c054) != 0xb6);
    setUnitObjPosition(0,(int)sVar4);
LAB_0006bff2:
    sVar4 = sVar4 + 1;
    iVar3 = iVar3 + 0x66;
  } while( true );
}

