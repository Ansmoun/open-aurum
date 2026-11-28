// getActionPopupType @ 000399e8

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00039ac8) */
/* WARNING: Removing unreachable block (ram,0x00039ac8) */

int getActionPopupType(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  char cVar4;
  int iVar5;
  
  iVar5 = DAT_00039b00;
  iVar2 = getPopupType();
  iVar5 = iVar5 + 0x399f6;
  cVar4 = **(char **)(iVar5 + DAT_00039b04);
  if (cVar4 == '\f') {
LAB_00039aa2:
    cVar4 = '\x12';
  }
  else {
    if (cVar4 < '\r') {
      if (cVar4 == '\x02') {
        if (iVar2 == 0) {
          cVar4 = -1;
          if (((short *)**(undefined4 **)(iVar5 + DAT_00039b0c) != (short *)0x0) &&
             (uVar3 = (uint)*(char *)(*(int *)(iVar5 + DAT_00039b08) +
                                      *(short *)**(undefined4 **)(iVar5 + DAT_00039b0c) * 9 + 7),
             uVar3 < 6)) {
                    /* WARNING: Could not recover jumptable at 0x00039ac8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
            iVar5 = (*(code *)(&switchD_00039ac8::switchdataD_00039acc +
                              (uint)(&switchD_00039ac8::switchdataD_00039acc)[uVar3] * 2))();
            return iVar5;
          }
          goto switchD_00039ac8_default;
        }
        if ((-1 < iVar2) && (iVar2 - 0x11U < 2)) goto LAB_00039aa2;
      }
      else if (cVar4 == '\x04') {
        cVar1 = **(char **)(iVar5 + DAT_00039b10);
        if (cVar1 == '\x01') {
          iVar5 = checkRegistQuickSlotSkill((int)**(char **)(iVar5 + DAT_00039b14));
          cVar4 = '\v' - (iVar5 == 0);
          goto switchD_00039ac8_default;
        }
        cVar4 = '\t';
        if ((cVar1 == '\x02') || (cVar4 = '\x12', cVar1 == '\0')) goto switchD_00039ac8_default;
      }
      else if (cVar4 == '\x01') {
        cVar4 = '\x12';
        if ((iVar2 != 0xb) &&
           (cVar4 = '\a',
           *(char *)(*(int *)(iVar5 + DAT_00039b08) +
                     *(short *)**(undefined4 **)(iVar5 + DAT_00039b0c) * 9 + 7) == '\0')) {
          cVar4 = '\x13';
        }
        goto switchD_00039ac8_default;
      }
    }
    else {
      if (cVar4 == '\x16') goto LAB_00039aa2;
      if (cVar4 == '\x1b') {
        cVar4 = (**(char **)(iVar5 + DAT_00039b1c) == '\0') + '\x10';
        goto switchD_00039ac8_default;
      }
      if (cVar4 == '\x15') {
        cVar4 = (**(char **)(iVar5 + DAT_00039b18) == '\0') + '\x0e';
        goto switchD_00039ac8_default;
      }
    }
    cVar4 = -1;
  }
switchD_00039ac8_default:
  return (int)cVar4;
}

