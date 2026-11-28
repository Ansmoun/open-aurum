// cashItemPayquestionPopupIphoneTouch @ 0004f7cc

void cashItemPayquestionPopupIphoneTouch(void)

{
  short sVar1;
  short sVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  int *piVar11;
  int iVar12;
  int *piVar13;
  short local_88;
  short local_86;
  int local_1c;
  
  iVar12 = DAT_0004fab0 + 0x4f7d8;
  piVar13 = *(int **)(iVar12 + DAT_0004fab4);
  local_1c = *piVar13;
  puVar3 = (undefined4 *)getTouchEvent();
  iVar4 = getPopupArea();
  iVar5 = readyTouchPress();
  if (iVar5 != 0) goto LAB_0004fa9e;
  iVar5 = closePointToRect(*puVar3,puVar3[1],*(undefined4 *)(iVar4 + 0x20),
                           *(undefined4 *)(iVar4 + 0x24),*(undefined4 *)(iVar4 + 0x30),
                           *(undefined4 *)(iVar4 + 0x34));
  if (iVar5 == 0) {
    iVar4 = closePointToRect(*puVar3,puVar3[1],*(undefined4 *)(iVar4 + 0x28),
                             *(undefined4 *)(iVar4 + 0x2c),*(undefined4 *)(iVar4 + 0x30),
                             *(undefined4 *)(iVar4 + 0x34));
    if (iVar4 != 0) {
      setPopupType(0);
    }
    goto LAB_0004fa9e;
  }
  iVar4 = getSelectIndex();
  iVar5 = *(int *)(iVar12 + DAT_0004fab8);
  if ((*(short *)(iVar5 + iVar4 * 8 + 4) < 5) ||
     (iVar4 = getSelectIndex(), 0x14 < *(short *)(iVar5 + iVar4 * 8 + 2))) {
    iVar4 = DAT_0004fabc + 0x4f846;
    uVar8 = 4;
LAB_0004f85c:
    uVar9 = DAT_0004fac4;
  }
  else {
    iVar4 = getSelectIndex();
    piVar11 = *(int **)(iVar12 + DAT_0004fb0c);
    if (*piVar11 < (int)*(short *)(iVar5 + iVar4 * 8 + 4)) {
      uVar8 = 4;
      iVar4 = DAT_0004fac0 + 0x4f858;
      goto LAB_0004f85c;
    }
    iVar4 = getSelectIndex();
    if (*(short *)(iVar4 * 8 + iVar5) == DAT_0004fac8) {
      pcVar7 = *(char **)(iVar12 + DAT_0004facc);
      if (*pcVar7 < 'p') {
        iVar6 = *piVar11;
        iVar4 = getSelectIndex();
        *piVar11 = iVar6 - *(short *)(iVar5 + iVar4 * 8 + 4);
        *pcVar7 = *pcVar7 + '\x10';
        saveData((int)**(char **)(iVar12 + DAT_0004fad0));
        saveList();
        iVar4 = DAT_0004fad4 + 0x4f8b2;
      }
      else {
        iVar4 = DAT_0004fad8 + 0x4f8b8;
      }
    }
    else {
      iVar4 = getSelectIndex();
      if (*(short *)(iVar4 * 8 + iVar5) == DAT_0004fadc) {
        pcVar7 = *(char **)(iVar12 + DAT_0004fae0);
        if (*pcVar7 < '@') {
          iVar6 = *piVar11;
          iVar4 = getSelectIndex();
          *piVar11 = iVar6 - *(short *)(iVar5 + iVar4 * 8 + 4);
          *pcVar7 = *pcVar7 + '\x10';
          saveData((int)**(char **)(iVar12 + DAT_0004fad0));
          saveList();
          iVar4 = DAT_0004fae4 + 0x4f914;
        }
        else {
          iVar4 = DAT_0004fae8 + 0x4f91a;
        }
      }
      else {
        iVar4 = getSelectIndex();
        if (*(short *)(iVar4 * 8 + iVar5) == DAT_0004faec) {
          pcVar7 = *(char **)(iVar12 + DAT_0004faf0);
          if (*pcVar7 < '`') {
            iVar6 = *piVar11;
            iVar4 = getSelectIndex();
            *piVar11 = iVar6 - *(short *)(iVar5 + iVar4 * 8 + 4);
            *pcVar7 = *pcVar7 + '\x10';
            saveData((int)**(char **)(iVar12 + DAT_0004fad0));
            saveList();
            iVar4 = DAT_0004faf4 + 0x4f96c;
          }
          else {
            iVar4 = DAT_0004faf8 + 0x4f972;
          }
        }
        else {
          iVar4 = getSelectIndex();
          sVar1 = *(short *)(iVar4 * 8 + iVar5);
          iVar4 = getSelectIndex();
          iVar4 = checkFullInven((int)sVar1,(int)*(short *)(iVar5 + iVar4 * 8 + 2));
          if (iVar4 != 2) {
            uVar8 = 1;
            iVar4 = DAT_0004fafc + 0x4f99e;
            goto LAB_0004f85c;
          }
          iVar4 = getSelectIndex();
          sVar2 = *(short *)(iVar4 * 8 + iVar5);
          sVar1 = *(short *)(iVar5 + iVar4 * 8 + 2);
          iVar6 = (int)sVar2;
          memset(&local_88,0,0x6a);
          iVar4 = checkPackageItem(iVar6);
          if (iVar4 == 0) {
            putItemToInven(iVar6,(int)sVar1,0);
          }
          else {
            local_88 = sVar2;
            local_86 = sVar1;
            setPackageItemInfoIphone(&local_88,iVar6);
            iVar6 = *(int *)(iVar12 + DAT_0004fb00);
            iVar4 = searchEmptyIdx(iVar6,(int)**(char **)(iVar12 + DAT_0004facc));
            putItemToInven((int)local_88,(int)local_86,0);
            memcpy((void *)(iVar6 + iVar4 * 0x6a),&local_88,0x6a);
          }
          iVar10 = *piVar11;
          iVar6 = getSelectIndex();
          iVar4 = DAT_0004fad0;
          *piVar11 = iVar10 - *(short *)(iVar5 + iVar6 * 8 + 4);
          saveData((int)**(char **)(iVar12 + iVar4));
          saveList();
          iVar4 = DAT_0004fb04 + 0x4fa58;
        }
      }
    }
    uVar8 = 1;
    uVar9 = DAT_0004fb08;
  }
  setPopupInfo(0,0xffffffff,iVar4,uVar9,0xffffffff,uVar8);
LAB_0004fa9e:
  if (local_1c != *piVar13) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

