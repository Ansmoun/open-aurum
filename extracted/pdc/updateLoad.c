// updateLoad @ 00032b90

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00032c74) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00032bb6) */
/* WARNING: Removing unreachable block (ram,0x00032c74) */
/* WARNING: Removing unreachable block (ram,0x00032bb6) */

void updateLoad(void)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = getLoadType();
  pcVar2 = *(char **)(DAT_00032cd0 + 0x32b9e + DAT_00032cd4);
  if (iVar1 == 0) {
    if ((int)*pcVar2 - 1U < 8) {
                    /* WARNING: Could not recover jumptable at 0x00032bb6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_00032bb6::switchdataD_00032bba + (uint)*(byte *)(*pcVar2 + 0x32bb9) * 2))
                ();
      return;
    }
  }
  else if ((iVar1 == 3) && ((int)*pcVar2 - 1U < 6)) {
                    /* WARNING: Could not recover jumptable at 0x00032c74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_00032c74::switchdataD_00032c78 + (uint)*(byte *)(*pcVar2 + 0x32c77) * 2))();
    return;
  }
  *pcVar2 = *pcVar2 + '\x01';
  return;
}

