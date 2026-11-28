// itemSelectPopupKey @ 0003db30

void itemSelectPopupKey(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  
  iVar4 = getItemInfoTotalLine();
  iVar8 = DAT_0003dc3c;
  iVar5 = getDrawItemInfoStartY();
  iVar8 = iVar8 + 0x3db44;
  if (**(char **)(iVar8 + DAT_0003dc40) == '\0') {
    return;
  }
  iVar7 = **(int **)(iVar8 + DAT_0003dc44);
  if (iVar7 == -1) {
LAB_0003db94:
    if (iVar4 < 4) {
      return;
    }
    iVar8 = iVar5 + 0x14;
    if (iVar8 < 0x3f) goto LAB_0003dc0e;
  }
  else {
    if (iVar7 < 0) {
      if (iVar7 == -4) {
LAB_0003dbe2:
        if (**(char **)(iVar8 + DAT_0003dc48) < 1) {
          return;
        }
        cVar3 = **(char **)(iVar8 + DAT_0003dc4c);
        cVar6 = '\0';
        if ((int)cVar3 != **(char **)(iVar8 + DAT_0003dc48) + -1) {
          cVar6 = cVar3 + '\x01';
        }
        **(char **)(iVar8 + DAT_0003dc4c) = cVar6;
        goto LAB_0003dc0c;
      }
      if (iVar7 < -3) {
        if (iVar7 != -0x10) {
          if (iVar7 != -5) {
            return;
          }
LAB_0003dc14:
          setItemSelectIndex((int)**(char **)(iVar8 + DAT_0003dc4c));
          setSelectedButtonType(0x11);
          return;
        }
LAB_0003dc28:
        setPopupType(0);
        freeTmpItemInven();
        play(0x1c,0);
        return;
      }
      if (iVar7 != -3) {
        if (iVar7 != -2) {
          return;
        }
LAB_0003dba0:
        if (iVar4 < 4) {
          return;
        }
        iVar8 = iVar4 * -0x14 + 0x7a;
        if (iVar8 < iVar5 + -0x14) {
          iVar8 = iVar5 + -0x14;
        }
        goto LAB_0003dc0e;
      }
    }
    else if (iVar7 != 0x34) {
      if (iVar7 < 0x35) {
        if (iVar7 == 0x30) goto LAB_0003dc28;
        if (iVar7 != 0x32) {
          return;
        }
        goto LAB_0003db94;
      }
      if (iVar7 != 0x36) {
        if (iVar7 < 0x36) goto LAB_0003dc14;
        if (iVar7 != 0x38) {
          return;
        }
        goto LAB_0003dba0;
      }
      goto LAB_0003dbe2;
    }
    bVar1 = **(byte **)(iVar8 + DAT_0003dc48);
    if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) {
      return;
    }
    bVar2 = **(byte **)(iVar8 + DAT_0003dc4c);
    if (bVar2 == 0) {
      bVar2 = bVar1;
    }
    **(byte **)(iVar8 + DAT_0003dc4c) = bVar2 - 1;
  }
LAB_0003dc0c:
  iVar8 = 0x3e;
LAB_0003dc0e:
  setDrawItemInfoStartY(iVar8);
  return;
}

