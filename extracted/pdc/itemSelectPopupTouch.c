// itemSelectPopupTouch @ 0003dc50

void itemSelectPopupTouch(void)

{
  byte bVar1;
  char cVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  int iVar9;
  int *piVar10;
  char *pcVar11;
  byte bVar12;
  int *piVar13;
  int iVar14;
  
  puVar3 = (undefined4 *)getTouchEvent();
  iVar4 = getItemInfoTotalLine();
  iVar5 = getDrawItemInfoStartY();
  iVar14 = DAT_0003de98;
  setItemSelectIndex(0xffffffff);
  iVar14 = iVar14 + 0x3dc76;
  if (puVar3[5] == 1) {
    *(int *)(DAT_0003de9c + 0x3dc84) = iVar5;
  }
  iVar6 = readyTouchPress();
  if (iVar6 != 0) {
    return;
  }
  piVar13 = *(int **)(iVar14 + DAT_0003dea0);
  iVar9 = *piVar13;
  piVar10 = *(int **)(iVar14 + DAT_0003dea4);
  iVar7 = *piVar10;
  iVar6 = closePointToRect(*puVar3,puVar3[1],iVar9 + -100,iVar7 + 10,0xb4,0x1e);
  if (iVar6 == 0) {
    iVar6 = closePointToRect(*puVar3,puVar3[1],iVar9 + -100,iVar7 + 0x28,0xb4,0x1e);
    if (iVar6 != 0) {
      if (iVar4 < 4) {
        return;
      }
      iVar14 = iVar4 * -0x14 + 0x7a;
      if (iVar14 < iVar5 + -0x14) {
        iVar14 = iVar5 + -0x14;
      }
      goto LAB_0003de90;
    }
    iVar5 = *piVar10;
    iVar4 = closePointToRect(*puVar3,puVar3[1],**(int **)(iVar14 + DAT_0003dea8) + -0x1e,0,0x1e,0x1e
                            );
    if (iVar4 != 0) {
      setPopupType(0);
      freeTmpItemInven();
      play(0x1c,0);
      return;
    }
    iVar4 = closePointToRect(*puVar3,puVar3[1],*piVar13 + -0x32,*piVar10 + 0x5d,100,0x1e);
    if (iVar4 != 0) {
      setItemSelectIndex((int)**(char **)(iVar14 + DAT_0003deac));
      setSelectedButtonType(0x11);
      return;
    }
    iVar6 = iVar5 + -0x4f;
    iVar4 = closePointToRect(*puVar3,puVar3[1],*piVar13 + -0x96,iVar6,0x28,0x1e);
    if (iVar4 == 0) {
      iVar4 = closePointToRect(*puVar3,puVar3[1],*piVar13 + 0x6e,iVar6,0x28,0x1e);
      if (iVar4 == 0) {
        iVar4 = *piVar13 + -0x6e;
        bVar1 = 0xff;
        bVar12 = 0;
        do {
          iVar6 = closePointToRect(*puVar3,puVar3[1],iVar4,iVar5 + -99,0x28,0x23);
          if (iVar6 != 0) {
            bVar1 = bVar12;
          }
          bVar12 = bVar12 + 1;
          iVar4 = iVar4 + 0x2d;
        } while (bVar12 != 5);
        if (4 < bVar1) {
          return;
        }
        cVar8 = **(char **)(iVar14 + DAT_0003deb0);
        if (cVar8 < '\x01') {
          return;
        }
        pcVar11 = *(char **)(iVar14 + DAT_0003deac);
        cVar2 = __divsi3((int)*pcVar11,5);
        cVar2 = bVar1 + cVar2 * '\x05';
        if (cVar2 < cVar8) {
          *pcVar11 = cVar2;
        }
      }
      else {
        cVar8 = **(char **)(iVar14 + DAT_0003deb0);
        if (cVar8 < 1) {
          return;
        }
        iVar4 = cVar8 + -1;
        pcVar11 = *(char **)(iVar14 + DAT_0003deac);
        cVar2 = *pcVar11;
        if (cVar2 == iVar4) {
          *pcVar11 = '\0';
        }
        else {
          cVar8 = cVar8 + -1;
          if (cVar2 + 4 < iVar4) {
            cVar8 = cVar2 + '\x05';
          }
          *pcVar11 = cVar8;
        }
      }
    }
    else {
      bVar12 = **(byte **)(iVar14 + DAT_0003deb0);
      if (bVar12 == 0 || (int)((uint)bVar12 * 0x1000000) < 0) {
        return;
      }
      pcVar11 = *(char **)(iVar14 + DAT_0003deac);
      cVar8 = *pcVar11;
      if (cVar8 == '\0') {
        *pcVar11 = bVar12 - 1;
      }
      else {
        cVar2 = '\0';
        if ('\x04' < cVar8) {
          cVar2 = cVar8 + -5;
        }
        *pcVar11 = cVar2;
      }
    }
  }
  else {
    if (iVar4 < 4) {
      return;
    }
    iVar14 = iVar5 + 0x14;
    if (iVar14 < 0x3f) goto LAB_0003de90;
  }
  iVar14 = 0x3e;
LAB_0003de90:
  setDrawItemInfoStartY(iVar14);
  return;
}

