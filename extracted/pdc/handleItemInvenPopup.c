// handleItemInvenPopup @ 0004e4ac

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0004e4ba) */
/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0004e6fc) */
/* WARNING: Removing unreachable block (ram,0x0004e4ba) */
/* WARNING: Removing unreachable block (ram,0x0004e6fc) */

undefined8 handleItemInvenPopup(int param_1,undefined4 param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 uVar5;
  undefined1 *puVar6;
  int iVar7;
  int *piVar8;
  int local_20;
  undefined4 local_1c;
  
  iVar7 = DAT_0004e780 + 0x4e4b6;
  local_20 = param_1;
  local_1c = param_2;
  switch(param_1) {
  case 0:
    inGameMenuItemInvenTouch();
    inGameMenuItemInvenKey();
    break;
  default:
    drawBasePopup();
    break;
  case 4:
    drawQuestionPopup();
    questionPopupTouch();
    iVar3 = questionPopupKey();
    if ((iVar3 == 0) || (**(char **)(iVar7 + DAT_0004e7a0) != '\0')) break;
    iVar3 = getSelectedButtonType();
    if (iVar3 != 3) {
      if (iVar3 == 0x11) {
        if ((short *)**(undefined4 **)(iVar7 + DAT_0004e824) != (short *)0x0) {
          iVar3 = (int)*(short *)**(undefined4 **)(iVar7 + DAT_0004e824);
          cVar1 = *(char *)(iVar3 * 9 + *(int *)(iVar7 + DAT_0004e828));
          if (cVar1 == '\x12') {
            crystalEquipPopupSelect();
          }
          else if ((cVar1 == '\x1e') && (iVar3 == DAT_0004e82c)) {
            crystalExtractSelect();
          }
        }
        break;
      }
      if (iVar3 != 1) break;
      sVar2 = *(short *)**(undefined4 **)(iVar7 + DAT_0004e7c8);
      iVar3 = getItemInvenType((int)sVar2);
      if (iVar3 == 0) {
        cVar1 = getSortIndex((int)**(char **)(iVar7 + DAT_0004e7cc));
      }
      else {
        cVar1 = **(char **)(iVar7 + DAT_0004e7d0);
      }
      iVar7 = removeItemFromInvenUseIdx((int)sVar2,1,(int)cVar1);
      if (iVar7 == 0) break;
      iVar7 = DAT_0004e7d4 + 0x4e6ec;
LAB_0004e638:
      uVar4 = DAT_0004e79c;
LAB_0004e63a:
      local_1c = 1;
      local_20 = -1;
      setPopupInfo(0,0xffffffff,iVar7,uVar4);
      break;
    }
    uVar4 = getPopupNextStepType();
    switch(uVar4) {
    case 0:
      if (((short *)**(undefined4 **)(iVar7 + DAT_0004e7c8) == (short *)0x0) ||
         (iVar7 = useItem((int)*(short *)**(undefined4 **)(iVar7 + DAT_0004e7c8),
                          **(undefined4 **)(iVar7 + DAT_0004e7d8),0xffffffff), iVar7 != 0))
      goto switchD_0004e6fc_caseD_1;
      iVar7 = DAT_0004e7dc + 0x4e778;
LAB_0004e77a:
      uVar4 = DAT_0004e7e0;
      goto LAB_0004e63a;
    default:
      goto switchD_0004e6fc_caseD_1;
    case 4:
      setPopupType(5);
      uVar4 = 1;
      break;
    case 5:
      setPopupType(5);
      uVar4 = 2;
      break;
    case 6:
      setPopupType(5);
      uVar4 = 3;
      break;
    case 7:
      setPopupType(5);
      uVar4 = 4;
      break;
    case 8:
      if (**(int **)(iVar7 + DAT_0004e7c8) != 0) {
        putPackageItemToInven();
      }
      goto switchD_0004e6fc_caseD_1;
    }
    setProcessingType(uVar4);
    setProcessingCounter(0);
    break;
  case 5:
    drawMakingItemPopup();
    break;
  case 10:
    drawLeftRightQuestionPopup();
    leftRightQuestionPopupTouch();
    leftRightQuestionPopupKey();
    break;
  case 0xc:
    drawDeleteMultiItemPopup();
    deleteMultiItemPopupTouch();
    deleteMultiItemPopupKey();
    break;
  case 0xd:
    drawQuickSlotPopup();
    quickSlotPopupTouch();
    quickSlotPopupKey();
    break;
  case 0x10:
    drawCrystalEqupInvenQuestionPopup();
    crystalEqupInvenQuestionPopupTouch();
    crystalEqupInvenQuestionPopupKey();
    break;
  case 0x11:
  case 0x12:
    if ((param_1 == 0x11) && (**(char **)(iVar7 + DAT_0004e784) == '\x01')) {
      iVar3 = DAT_0004e788;
    }
    else {
      iVar3 = DAT_0004e78c;
    }
    drawItemSelectPopup(*(undefined4 *)(iVar7 + iVar3));
    drawCancelButton();
    itemSelectPopupTouch();
    itemSelectPopupKey();
    if ((**(char **)(iVar7 + DAT_0004e790) < '\x01') || (iVar3 = getItemSelectIndex(), iVar3 < 0))
    break;
    freeTmpItemInven();
    if (param_1 == 0x11) {
      iVar3 = DAT_0004e794 + 0x4e582;
    }
    else {
      iVar3 = getMainInvenItemIndex();
      sVar2 = getCrystalSocketCount(iVar3 * 0x6a + *(int *)(iVar7 + DAT_0004e78c));
      iVar3 = checkFullInven(0x284,(int)sVar2);
      if (iVar3 != 2) {
        iVar7 = DAT_0004e7a4 + 0x4e5cc;
        goto LAB_0004e77a;
      }
      iVar3 = DAT_0004e798 + 0x4e5aa;
    }
    local_1c = 4;
    local_20 = -1;
    setPopupInfo(0,0xffffffff,iVar3,DAT_0004e79c);
    uVar5 = 0;
    puVar6 = *(undefined1 **)(iVar7 + DAT_0004e7a0);
    goto LAB_0004e5be;
  case 0x1b:
  case 0x1c:
    drawQuestionPopup();
    questionPopupTouch();
    iVar3 = questionPopupKey();
    if ((iVar3 == 0) || (**(char **)(iVar7 + DAT_0004e7a0) != '\0')) break;
    if (param_1 == 0x1b) {
      piVar8 = *(int **)(iVar7 + DAT_0004e7a8);
      *piVar8 = *piVar8 + -9;
      **(char **)(iVar7 + DAT_0004e7ac) = **(char **)(iVar7 + DAT_0004e7ac) + '\x10';
      shareSaveData();
      saveGemData(*piVar8);
      iVar7 = DAT_0004e7b0 + 0x4e634;
      goto LAB_0004e638;
    }
    **(undefined1 **)(iVar7 + DAT_0004e7b8) = (char)**(undefined4 **)(iVar7 + DAT_0004e7b4);
    **(undefined1 **)(iVar7 + DAT_0004e7c0) = **(undefined1 **)(iVar7 + DAT_0004e7bc);
    setGamePlayStatus(4);
    changeInGameMenu(0x22,1);
    uVar5 = 1;
    puVar6 = *(undefined1 **)(iVar7 + DAT_0004e7c4);
LAB_0004e5be:
    *puVar6 = uVar5;
  }
switchD_0004e6fc_caseD_1:
  return CONCAT44(local_1c,local_20);
}

