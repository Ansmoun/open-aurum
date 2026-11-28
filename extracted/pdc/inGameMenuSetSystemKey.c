// inGameMenuSetSystemKey @ 00044648

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000446b0) */
/* WARNING: Removing unreachable block (ram,0x000446b0) */

undefined8 inGameMenuSetSystemKey(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar1 = getSelectIndex();
  iVar4 = DAT_00044754 + 0x44658;
  local_18 = param_1;
  local_14 = param_2;
  if (**(char **)(iVar4 + DAT_00044758) == '\0') goto LAB_00044752;
  iVar3 = **(int **)(iVar4 + DAT_0004475c);
  if (iVar3 == -1) {
LAB_00044692:
    iVar4 = 3;
    if (iVar1 != 0) {
      iVar4 = iVar1 + -1;
    }
LAB_000446a4:
    setSelectIndex(iVar4);
    goto LAB_00044752;
  }
  if (-1 < iVar3) {
    if (iVar3 == 0x32) goto LAB_00044692;
    if (0x32 < iVar3) {
      if (iVar3 != 0x35) {
        if (iVar3 != 0x38) goto LAB_00044752;
        goto LAB_0004469c;
      }
      goto code_r0x000446ae;
    }
    if (iVar3 != 0x30) goto LAB_00044752;
LAB_0004473a:
    changeInGameMenu(0x1c,0);
    uVar2 = 0x1c;
    **(undefined1 **)(iVar4 + DAT_00044778) = 8;
    goto LAB_0004474c;
  }
  if (iVar3 != -5) {
    if (iVar3 != -2) {
      if (iVar3 != -0x10) goto LAB_00044752;
      goto LAB_0004473a;
    }
LAB_0004469c:
    iVar4 = 0;
    if (iVar1 != 3) {
      iVar4 = iVar1 + 1;
    }
    goto LAB_000446a4;
  }
code_r0x000446ae:
  switch(iVar1) {
  case 0:
    iVar1 = canISave();
    if (iVar1 != 0) {
      setPopupInfo(0,0xffffffff,DAT_00044760 + 0x446d0,DAT_00044764);
      uVar2 = 1;
      **(undefined1 **)(iVar4 + DAT_00044768) = 0;
      goto LAB_00044732;
    }
    play(0x1b,0);
    local_14 = 1;
    local_18 = 0xffffffff;
    setPopupInfo(0,0xffffffff,DAT_0004476c + 0x446f8,DAT_00044770);
    break;
  case 1:
    uVar2 = 9;
    goto LAB_0004470a;
  case 2:
    uVar2 = 10;
LAB_0004470a:
    changeInGameMenu(uVar2,0);
    break;
  case 3:
    setPopupInfo(0,0xffffffff,DAT_00044774 + 0x4471e,DAT_00044764);
    uVar2 = 3;
    **(undefined1 **)(iVar4 + DAT_00044768) = 0;
LAB_00044732:
    local_14 = 4;
    local_18 = 0xffffffff;
    setPopupNextStepType(uVar2);
  }
  uVar2 = 0x1b;
LAB_0004474c:
  play(uVar2,0);
LAB_00044752:
  return CONCAT44(local_14,local_18);
}

