// handleShopPopup @ 00047b5c

void handleShopPopup(int param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  byte *pbVar5;
  short *psVar6;
  int iVar7;
  undefined4 *puVar8;
  char *pcVar9;
  int iVar10;
  short sVar11;
  
  iVar10 = DAT_00047d1c + 0x47b66;
  if (param_1 != 4) {
    if (param_1 < 5) {
      if (param_1 == 0) {
        shopTouch();
        shopKey();
        return;
      }
    }
    else {
      if (param_1 == 0xe) {
        drawBuyMultiItemPopup();
        buyMultiItemPopupTouch();
        buyMultiItemPopupKey();
        return;
      }
      if (param_1 == 0xf) {
        drawSellMultiItemPopup();
        sellMultiItemPopupTouch();
        sellMultiItemPopupKey();
        return;
      }
    }
    drawBasePopup();
    return;
  }
  drawQuestionPopup();
  questionPopupTouch();
  iVar3 = questionPopupKey();
  if (iVar3 == 0) {
    return;
  }
  if (**(char **)(iVar10 + DAT_00047d20) != '\0') {
    return;
  }
  puVar8 = *(undefined4 **)(iVar10 + DAT_00047d28);
  if (**(char **)(iVar10 + DAT_00047d24) == '\0') {
    uVar4 = getItemSellPrice(*puVar8);
    resetMyMoney(uVar4,0);
    iVar10 = removeItemFromInvenUseIdx
                       ((int)*(short *)*puVar8,1,(int)**(char **)(iVar10 + DAT_00047d40));
    if (iVar10 == 0) {
      uVar4 = getItemSellPrice(*puVar8);
      resetMyMoney(uVar4,1);
      return;
    }
    iVar10 = DAT_00047d60 + 0x47cfa;
LAB_00047cfe:
    uVar4 = DAT_00047d64;
  }
  else {
    psVar6 = (short *)*puVar8;
    if (psVar6 == (short *)0x0) {
      return;
    }
    pbVar5 = *(byte **)(iVar10 + DAT_00047d2c);
    iVar3 = *(int *)(iVar10 + DAT_00047d30);
    if (*pbVar5 - 3 < 2) {
      cVar2 = '\0';
      if (*(byte *)(psVar6 + 9) < 5) {
        cVar2 = *(char *)(DAT_00047d34 + (uint)*(byte *)(psVar6 + 9) + 0x47c16);
      }
      sVar11 = 0;
      iVar3 = *(int *)(iVar3 + *psVar6 * 4) * (int)cVar2;
      cVar2 = checkFullInven((int)*psVar6,1);
    }
    else {
      iVar7 = **(int **)(iVar10 + DAT_00047d38);
      **(int **)(iVar10 + DAT_00047d3c) = iVar7;
      sVar11 = *(short *)(**(char **)(iVar10 + DAT_00047d40) * 2 + iVar7);
      cVar2 = checkFullInven((int)sVar11,1);
      iVar3 = *(int *)(iVar3 + sVar11 * 4);
    }
    if (**(int **)(iVar10 + DAT_00047d44) < iVar3) {
      iVar10 = DAT_00047d58 + 0x47cc0;
    }
    else {
      if (cVar2 == '\x02') {
        resetMyMoney(iVar3,1);
        bVar1 = *pbVar5;
        if (bVar1 == 3) {
          iVar3 = DAT_00047d48;
LAB_00047c76:
          pcVar9 = *(char **)(iVar10 + iVar3);
          iVar10 = moveItemShopToInven((int)*pcVar9);
          if (iVar10 != 0) {
            removeShopItem((int)*pcVar9);
          }
        }
        else {
          if (bVar1 == 4) {
            iVar3 = DAT_00047d4c;
            goto LAB_00047c76;
          }
          putItemToInven((int)sVar11,1,0);
        }
        iVar10 = DAT_00047d50 + 0x47ca6;
        goto LAB_00047cfe;
      }
      if (cVar2 != '\x03') {
        return;
      }
      iVar10 = DAT_00047d54 + 0x47cb6;
    }
    uVar4 = DAT_00047d5c;
  }
  setPopupInfo(0,0xffffffff,iVar10,uVar4,0xffffffff,1);
  return;
}

