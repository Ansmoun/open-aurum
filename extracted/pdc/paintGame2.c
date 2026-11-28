// paintGame2 @ 00032ec4

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00032eda) */
/* WARNING: Removing unreachable block (ram,0x00032eda) */

void paintGame2(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = DAT_00032f6c;
  keyPressed2();
  iVar2 = iVar2 + 0x32ed2;
  if (**(int **)(iVar2 + DAT_00032f70) - 1U < 4) {
                    /* WARNING: Could not recover jumptable at 0x00032eda. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_00032eda::switchdataD_00032ede +
              (uint)*(byte *)(**(int **)(iVar2 + DAT_00032f70) + 0x32edd) * 2))();
    return;
  }
  drawFrontScreenEffect();
  cVar1 = **(char **)(iVar2 + DAT_00032f78);
  if (cVar1 != '\0') {
    cVar1 = cVar1 + -1;
  }
  **(char **)(iVar2 + DAT_00032f78) = cVar1;
  if (cVar1 == '\0') {
    **(undefined1 **)(iVar2 + DAT_00032f7c) = 0;
  }
  **(undefined1 **)(iVar2 + DAT_00032f80) = 1;
  **(undefined1 **)(iVar2 + DAT_00032f84) = 0;
  drawTouchEffect();
  initTouchEvent();
  play2();
  return;
}

