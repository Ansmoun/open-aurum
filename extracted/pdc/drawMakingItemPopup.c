// drawMakingItemPopup @ 0003ba70

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003bac8) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0003bb90) */
/* WARNING: Removing unreachable block (ram,0x0003bac8) */
/* WARNING: Removing unreachable block (ram,0x0003bb90) */

void drawMakingItemPopup(void)

{
  short sVar1;
  char cVar2;
  char *param3;
  undefined4 uVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  short *psVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  int iVar13;
  
  iVar13 = DAT_0003bcd8 + 0x3ba7c;
  iVar10 = **(int **)(iVar13 + DAT_0003bcdc);
  iVar6 = **(int **)(iVar13 + DAT_0003bce0);
  drawGameUIBox(iVar10 + -0x50,iVar6 + -0x3a,0xa0,0x75,0,1);
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar13 + DAT_0003bce4) + 0x8c),iVar10,iVar6 + -0x19,4,0);
  pcVar7 = *(char **)(iVar13 + DAT_0003bce8);
  if ((int)*pcVar7 - 1U < 4) {
                    /* WARNING: Could not recover jumptable at 0x0003bac8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_0003bac8::switchdataD_0003bacc + (uint)*(byte *)(*pcVar7 + 0x3bacb) * 2))();
    return;
  }
  iVar8 = *(int *)(iVar13 + DAT_0003bcf0);
  GRP_DrawSubImage(iVar10,iVar6 + -0x19,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar8 + 8) * 4 + *(int *)(iVar13 + DAT_0003bcec)),
                   *(char *)(iVar8 + 3) * 0x12,0,4,0);
  drawProcessingAni(iVar10,iVar6 + 0x19);
  iVar6 = **(int **)(iVar13 + DAT_0003bcf4) + 1;
  **(int **)(iVar13 + DAT_0003bcf4) = iVar6;
  if ((0x1d < iVar6) && (piVar11 = *(int **)(iVar13 + DAT_0003bcf8), *piVar11 != 0)) {
    setProcessingCounter(0);
    setPopupNextStepType(0);
    piVar12 = *(int **)(iVar13 + DAT_0003bcfc);
    useItem((int)*(short *)*piVar11,*piVar12,0xffffffff);
    if ((int)*pcVar7 - 1U < 4) {
                    /* WARNING: Could not recover jumptable at 0x0003bb90. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_0003bb90::switchdataD_0003bb94 + (uint)*(byte *)(*pcVar7 + 0x3bb93) * 2))
                ();
      return;
    }
    putItemToInven(0,1,(int)*(char *)(iVar8 + 1));
    iVar6 = *(int *)(iVar13 + DAT_0003bd00);
    if (*pcVar7 != '\x01') {
      pcVar7 = *(char **)(iVar13 + DAT_0003bd04);
      iVar4 = *(int *)(iVar13 + DAT_0003bd08);
      psVar9 = (short *)((*pcVar7 + -1) * 0x6a + iVar4);
      iVar10 = (int)*psVar9;
      sVar1 = *(short *)(*(int *)(iVar13 + DAT_0003bd0c) + iVar10 * 0x1a + 6);
      sVar5 = *(short *)(*piVar12 + 0x90);
      if ((sVar5 < 100) && (sVar5 < sVar1)) {
        sVar5 = sVar1;
      }
      setItemLevel(psVar9,iVar10,(int)*(char *)(iVar10 * 0x1a + *(int *)(iVar13 + DAT_0003bd0c) + 2)
                   ,(int)(short)(sVar5 + 5));
      psVar9[8] = *(short *)(*piVar12 + 0x90);
      cVar2 = *pcVar7;
      pcVar7 = (char *)getLocalizedString(DAT_0003bd10 + 0x3bc70);
      param3 = (char *)getLocalizedString(iVar6 + *psVar9 * 0x2d);
      sprintf((char *)(iVar4 + (cVar2 + -1) * 0x6a + 0x2a),(char *)(DAT_0003bd14 + 0x3bc94),pcVar7,
              param3);
    }
    uVar3 = getItemStrColor((int)*(char *)(iVar8 + 1));
    setPopupInfo(DAT_0003bd18 + 0x3bcbc,DAT_0003bd1c,iVar6,uVar3,0,3);
    saveData((int)**(char **)(iVar13 + DAT_0003bd20));
    saveList();
  }
  return;
}

