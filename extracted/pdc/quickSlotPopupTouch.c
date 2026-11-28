// quickSlotPopupTouch @ 0003aa58

void quickSlotPopupTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  short sVar5;
  short *psVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *piVar11;
  char *pcVar12;
  int iVar13;
  int *piVar14;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar9 = DAT_0003acd4 + 0x3aa68;
  iVar2 = readyTouchPress();
  if (iVar2 != 0) {
    return;
  }
  iVar2 = isPad();
  if (iVar2 == 0) {
    iVar10 = 0x32;
    iVar13 = 0x2a;
    iVar8 = 0x110;
    iVar2 = 0xfe;
  }
  else {
    iVar13 = *(int *)(*(int *)(iVar9 + DAT_0003acd8) + 0x10) + 10;
    iVar10 = *(int *)(*(int *)(iVar9 + DAT_0003acd8) + 0x14) + 10;
    iVar2 = *(int *)(*(int *)(iVar9 + DAT_0003acdc) + 0x18) + -5;
    iVar8 = *(int *)(*(int *)(iVar9 + DAT_0003acdc) + 0x1c) + -5;
  }
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar2,iVar8,iVar13,iVar10);
  if (iVar2 == 0) {
    local_20 = 0x2a;
    local_1c = 0x2a;
    piVar11 = *(int **)(iVar9 + DAT_0003ace4);
    piVar14 = *(int **)(iVar9 + DAT_0003ace8);
    cVar7 = '\0';
    do {
      iVar2 = (int)cVar7;
      if (iVar2 == 2) {
        local_28 = *piVar11 + -0x69;
        local_24 = *piVar14 + -0x93;
      }
      else if (iVar2 == 3) {
        local_28 = *piVar11 + -0x32;
        local_24 = *piVar14 + -0xa8;
      }
      else if (iVar2 == 1) {
        local_28 = *piVar11 + -0x93;
        local_24 = *piVar14 + -0x69;
      }
      else {
        local_28 = *piVar11 + -0xa8;
        local_24 = *piVar14 + -0x32;
      }
      iVar8 = isPad();
      if (iVar8 != 0) {
        iVar8 = *(int *)(iVar9 + DAT_0003acd8);
        iVar10 = *(int *)(iVar9 + DAT_0003acdc);
        if (iVar2 == 2) {
          local_28 = *(int *)(iVar10 + 0x3c);
          local_1c = *(int *)(iVar8 + 0x28);
          local_24 = *(int *)(iVar10 + 0x40);
          local_20 = *(int *)(iVar8 + 0x2c);
        }
        else if (iVar2 == 3) {
          local_28 = *(int *)(iVar10 + 0x48);
          local_1c = *(int *)(iVar8 + 0x30);
          local_24 = *(int *)(iVar10 + 0x4c);
          local_20 = *(int *)(iVar8 + 0x34);
        }
        else if (iVar2 == 1) {
          local_28 = *(int *)(iVar10 + 0x30);
          local_1c = *(int *)(iVar8 + 0x20);
          local_24 = *(int *)(iVar10 + 0x34);
          local_20 = *(int *)(iVar8 + 0x24);
        }
        else {
          local_28 = *(int *)(iVar10 + 0x24);
          local_1c = *(int *)(iVar8 + 0x18);
          local_24 = *(int *)(iVar10 + 0x28);
          local_20 = *(int *)(iVar8 + 0x1c);
        }
        local_28 = local_28 + -3;
        local_24 = local_24 + -3;
        local_1c = local_1c + 10;
        local_20 = local_20 + 10;
      }
      iVar13 = closePointToRect(*puVar1,puVar1[1],local_28 + -2,local_24 + -2,local_1c,local_20);
      iVar10 = DAT_0003acf0;
      iVar8 = DAT_0003ace0;
      if (iVar13 != 0) {
        pcVar4 = *(char **)(iVar9 + DAT_0003acec);
        *pcVar4 = cVar7;
        pcVar12 = *(char **)(iVar9 + iVar8);
        iVar10 = *(int *)(iVar9 + iVar10);
        iVar2 = iVar2 + *pcVar12 * 4;
        iVar13 = iVar2 * 10;
        cVar7 = **(char **)(iVar9 + DAT_0003acf4);
        *(char *)(iVar13 + iVar10) = cVar7;
        iVar8 = DAT_0003acfc;
        if (cVar7 == '\0') {
          iVar13 = iVar10 + iVar13;
          *(undefined2 *)(iVar13 + 2) =
               *(undefined2 *)
                (**(char **)(iVar9 + DAT_0003ad00) * 0x6a + *(int *)(iVar9 + DAT_0003ad04));
          resetSlotSum((int)(char)iVar2);
          *(undefined2 *)(iVar13 + 6) = 0x3c;
          *(undefined2 *)(iVar13 + 8) = 0x3c;
          if (*(char *)(*(short *)(iVar13 + 2) * 9 + *(int *)(iVar9 + DAT_0003ad08)) == '\x1a') {
            setInvenCooltimeCounter(0);
          }
        }
        else if (cVar7 == '\x03') {
          iVar13 = iVar10 + iVar13;
          cVar7 = **(char **)(iVar9 + DAT_0003acf8);
          *(short *)(iVar13 + 2) = (short)cVar7;
          sVar5 = *(short *)(*(int *)(iVar9 + iVar8) + cVar7 * 0x1a + 6) * 10;
          *(short *)(iVar13 + 6) = sVar5;
          *(short *)(iVar13 + 8) = sVar5;
        }
        iVar2 = *pcVar12 * 4 + (int)*pcVar4;
        iVar9 = iVar2 * 10;
        psVar6 = (short *)(iVar10 + 2);
        iVar8 = 0;
        goto LAB_0003ac4c;
      }
      cVar7 = cVar7 + '\x01';
    } while (cVar7 != '\x04');
    iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar11 + -0x24,4,0x1f,0x1f);
    if (iVar2 == 0) {
      return;
    }
    setPopupType(0);
    uVar3 = 0x1c;
  }
  else {
    uVar3 = 0x1c;
    **(byte **)(iVar9 + DAT_0003ace0) = **(byte **)(iVar9 + DAT_0003ace0) ^ 1;
  }
  goto LAB_0003acca;
  while( true ) {
    iVar8 = iVar8 + 1;
    psVar6 = psVar6 + 5;
    if (iVar8 == 8) break;
LAB_0003ac4c:
    if (((iVar8 != iVar2) && (*(char *)(iVar10 + iVar9) == (char)psVar6[-1])) &&
       (*(short *)(iVar10 + iVar9 + 2) == *psVar6)) {
      iVar10 = iVar10 + iVar8 * 10;
      *(undefined2 *)(iVar10 + 2) = 0xffff;
      *(undefined2 *)(iVar10 + 4) = 0;
      break;
    }
  }
  setPopupType(0);
  uVar3 = 0x1b;
LAB_0003acca:
  play(uVar3,0);
  return;
}

