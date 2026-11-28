// itemSelectPopupTouch2 @ 0003deb4

void itemSelectPopupTouch2(void)

{
  byte bVar1;
  char cVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  char *pcVar9;
  int iVar10;
  uint uVar11;
  int *piVar12;
  uint local_24;
  
  puVar3 = (undefined4 *)getTouchEvent();
  iVar4 = getItemInfoTotalLine();
  iVar5 = getDrawItemInfoStartY();
  iVar10 = DAT_0003e0d4;
  setItemSelectIndex(0xffffffff);
  iVar10 = iVar10 + 0x3deda;
  if (puVar3[5] == 1) {
    *(int *)(DAT_0003e0d8 + 0x3deec) = iVar5;
  }
  iVar6 = readyTouchPress();
  if (iVar6 != 0) {
    return;
  }
  piVar12 = *(int **)(iVar10 + DAT_0003e0dc);
  iVar7 = *piVar12;
  iVar6 = closePointToRect(*puVar3,puVar3[1],0x14,iVar7 + 10,0xf0,0x1e);
  if (iVar6 == 0) {
    iVar6 = closePointToRect(*puVar3,puVar3[1],0x14,iVar7 + 0x28,0xf0,0x1e);
    if (iVar6 != 0) {
      if (iVar4 < 4) {
        return;
      }
      iVar10 = iVar4 * -0x14 + 0x7a;
      if (iVar10 < iVar5 + -0x14) {
        iVar10 = iVar5 + -0x14;
      }
      goto LAB_0003e0ca;
    }
    iVar4 = closePointToRect(*puVar3,puVar3[1],**(int **)(iVar10 + DAT_0003e0e0) + -0x1e,0,0x1e,0x1e
                            );
    if (iVar4 != 0) {
      setPopupType(0);
      freeTmpItemInven();
      play(0x1c,0);
      return;
    }
    iVar4 = closePointToRect(*puVar3,puVar3[1],0x5a,*piVar12 + 0x5d,100,0x1e);
    if (iVar4 != 0) {
      setItemSelectIndex((int)**(char **)(iVar10 + DAT_0003e0e4));
      setSelectedButtonType(0x11);
      return;
    }
    iVar4 = closePointToRect(*puVar3,puVar3[1],0,0x55,0x1e,0x28);
    if (iVar4 == 0) {
      iVar4 = closePointToRect(*puVar3,puVar3[1],0xe6,0x55,0x28,0x28);
      if (iVar4 == 0) {
        iVar4 = *piVar12;
        local_24 = 0xff;
        uVar11 = 0;
        do {
          iVar5 = closePointToRect(*puVar3,puVar3[1],uVar11 * 0x2d + 0x19,iVar4 + -0x71,0x28,0x23);
          if (iVar5 != 0) {
            local_24 = uVar11 & 0xff;
          }
          uVar11 = uVar11 + 1;
        } while (uVar11 != 5);
        if (4 < local_24) {
          return;
        }
        cVar8 = **(char **)(iVar10 + DAT_0003e0e8);
        if (cVar8 < '\x01') {
          return;
        }
        pcVar9 = *(char **)(iVar10 + DAT_0003e0e4);
        cVar2 = __divsi3((int)*pcVar9,5);
        cVar2 = (char)local_24 + cVar2 * '\x05';
        if (cVar2 < cVar8) {
          *pcVar9 = cVar2;
        }
      }
      else {
        cVar8 = **(char **)(iVar10 + DAT_0003e0e8);
        if (cVar8 < 1) {
          return;
        }
        iVar4 = cVar8 + -1;
        pcVar9 = *(char **)(iVar10 + DAT_0003e0e4);
        cVar2 = *pcVar9;
        if (cVar2 == iVar4) {
          *pcVar9 = '\0';
        }
        else {
          cVar8 = cVar8 + -1;
          if (cVar2 + 4 < iVar4) {
            cVar8 = cVar2 + '\x05';
          }
          *pcVar9 = cVar8;
        }
      }
    }
    else {
      bVar1 = **(byte **)(iVar10 + DAT_0003e0e8);
      if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) {
        return;
      }
      pcVar9 = *(char **)(iVar10 + DAT_0003e0e4);
      cVar8 = *pcVar9;
      if (cVar8 == '\0') {
        *pcVar9 = bVar1 - 1;
      }
      else {
        cVar2 = '\0';
        if ('\x04' < cVar8) {
          cVar2 = cVar8 + -5;
        }
        *pcVar9 = cVar2;
      }
    }
  }
  else {
    if (iVar4 < 4) {
      return;
    }
    iVar10 = iVar5 + 0x14;
    if (iVar10 < 0x3f) goto LAB_0003e0ca;
  }
  iVar10 = 0x3e;
LAB_0003e0ca:
  setDrawItemInfoStartY(iVar10);
  return;
}

