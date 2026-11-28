// inGameMenuCharInfoKey @ 00040738

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00040806) */
/* WARNING: Removing unreachable block (ram,0x00040806) */

undefined8 inGameMenuCharInfoKey(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  undefined8 uVar6;
  
  iVar5 = DAT_000408d0 + 0x40742;
  if (**(char **)(iVar5 + DAT_000408d4) == '\0') goto switchD_00040806_default;
  iVar3 = **(int **)(iVar5 + DAT_000408d8);
  if (iVar3 == -1) {
LAB_0004079a:
    pcVar4 = *(char **)(iVar5 + DAT_000408dc);
    cVar1 = *pcVar4;
    cVar2 = '\x03';
LAB_000407c0:
    if (cVar1 != '\0') {
      cVar2 = cVar1 + -1;
    }
  }
  else {
    if (-1 < iVar3) {
      if (iVar3 != 0x34) {
        if (iVar3 < 0x35) {
          if (iVar3 == 0x30) goto LAB_0004083c;
          if (iVar3 != 0x32) goto switchD_00040806_default;
          goto LAB_0004079a;
        }
        if (iVar3 != 0x36) {
          if (iVar3 < 0x36) goto LAB_000407e0;
          if (iVar3 != 0x38) goto switchD_00040806_default;
          goto LAB_000407a6;
        }
        goto LAB_000407c8;
      }
LAB_000407b6:
      pcVar4 = *(char **)(iVar5 + DAT_000408e0);
      cVar1 = *pcVar4;
      cVar2 = '\x02';
      goto LAB_000407c0;
    }
    if (iVar3 == -4) {
LAB_000407c8:
      pcVar4 = *(char **)(iVar5 + DAT_000408e0);
      cVar1 = *pcVar4;
      cVar2 = '\0';
      if (cVar1 != '\x02') {
LAB_000407d6:
        cVar2 = cVar1 + '\x01';
      }
    }
    else {
      if (iVar3 < -3) {
        if (iVar3 != -0x10) {
          if (iVar3 != -5) goto switchD_00040806_default;
LAB_000407e0:
          play(0x1b,0);
          if ((0 < *(int *)(**(int **)(iVar5 + DAT_000408e4) + 0xc0)) &&
             ((uint)(int)**(char **)(iVar5 + DAT_000408dc) < 4)) {
                    /* WARNING: Could not recover jumptable at 0x00040806. Too many branches */
                    /* WARNING: Treating indirect jump as call */
            uVar6 = (*(code *)(&switchD_00040806::switchdataD_0004080a +
                              (uint)(&switchD_00040806::switchdataD_0004080a)
                                    [**(char **)(iVar5 + DAT_000408dc)] * 2))();
            return uVar6;
          }
          goto switchD_00040806_default;
        }
LAB_0004083c:
        cVar1 = **(char **)(iVar5 + DAT_000408fc);
        if (cVar1 == '\0') {
          if ((((**(short **)(iVar5 + DAT_00040900) == **(short **)(iVar5 + DAT_000408ec)) &&
               (**(short **)(iVar5 + DAT_00040904) == **(short **)(iVar5 + DAT_000408f0))) &&
              (**(short **)(iVar5 + DAT_00040908) == **(short **)(iVar5 + DAT_000408f4))) &&
             (**(short **)(iVar5 + DAT_0004090c) == **(short **)(iVar5 + DAT_000408f8))) {
            changeInGameMenu(0x1c);
          }
          else {
            param_2 = 4;
            param_1 = 0xffffffff;
            setPopupInfo(0,0xffffffff,DAT_00040910 + 0x408ae,DAT_00040914,0xffffffff,4,param_3);
          }
        }
        else if (cVar1 == '\x02') {
          **(char **)(iVar5 + DAT_000408fc) = '\0';
        }
        play(0x1c,0);
        goto switchD_00040806_default;
      }
      if (iVar3 == -3) goto LAB_000407b6;
      if (iVar3 != -2) goto switchD_00040806_default;
LAB_000407a6:
      pcVar4 = *(char **)(iVar5 + DAT_000408dc);
      cVar1 = *pcVar4;
      cVar2 = '\0';
      if (cVar1 != '\x03') goto LAB_000407d6;
    }
  }
  *pcVar4 = cVar2;
switchD_00040806_default:
  return CONCAT44(param_2,param_1);
}

