// crystalEqupInvenQuestionPopupTouch @ 0003ad0c

void crystalEqupInvenQuestionPopupTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  undefined1 uVar6;
  int *piVar7;
  undefined1 *puVar8;
  char *pcVar9;
  int iVar10;
  char *pcVar11;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = getPopupArea();
  iVar3 = readyTouchPress();
  iVar10 = DAT_0003ae2c + 0x3ad28;
  if (iVar3 == 0) {
    iVar3 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 0x20),
                             *(undefined4 *)(iVar2 + 0x24),*(undefined4 *)(iVar2 + 0x30),
                             *(undefined4 *)(iVar2 + 0x34));
    if (iVar3 == 0) {
      iVar3 = closePointToRect(*puVar1,puVar1[1],*(undefined4 *)(iVar2 + 0x28),
                               *(undefined4 *)(iVar2 + 0x2c),*(undefined4 *)(iVar2 + 0x30),
                               *(undefined4 *)(iVar2 + 0x34));
      if (iVar3 == 0) {
        iVar2 = closePointToRect(*puVar1,puVar1[1],
                                 *(int *)(iVar2 + 8) + *(int *)(iVar2 + 0x10) + -0x19,
                                 *(int *)(iVar2 + 0xc) + 8,0x28,0x28);
        if (iVar2 == 0) {
          return;
        }
        setPopupType(0);
        play(0x1c,0);
        return;
      }
      getItemList(0xb);
      setPopupType(0x11);
      uVar6 = 2;
      puVar8 = *(undefined1 **)(iVar10 + DAT_0003ae48);
    }
    else {
      freeTmpItemInven();
      **(undefined1 **)(iVar10 + DAT_0003ae30) = 0;
      iVar2 = DAT_0003ae38;
      pcVar11 = *(char **)(iVar10 + DAT_0003ae34);
      *pcVar11 = '\0';
      pcVar9 = *(char **)(iVar10 + iVar2);
      *pcVar9 = 'p';
      pvVar4 = malloc(0x70);
      **(undefined4 **)(iVar10 + DAT_0003ae3c) = pvVar4;
      piVar7 = *(int **)(iVar10 + DAT_0003ae40);
      *piVar7 = (int)pvVar4;
      for (iVar2 = 0; (char)iVar2 < *pcVar9; iVar2 = iVar2 + 1) {
        *(undefined1 *)(*piVar7 + iVar2) = 0xff;
      }
      iVar3 = 0;
      iVar2 = *(int *)(iVar10 + DAT_0003ae44);
      do {
        iVar5 = checkEmptySocketItem(iVar3 * 0x6a + iVar2);
        if (iVar5 != 0) {
          *(char *)(*piVar7 + (int)*pcVar11) = (char)iVar3;
          *pcVar11 = *pcVar11 + '\x01';
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 != 8);
      setPopupType(0x11);
      uVar6 = 1;
      puVar8 = *(undefined1 **)(iVar10 + DAT_0003ae48);
    }
    *puVar8 = uVar6;
  }
  return;
}

