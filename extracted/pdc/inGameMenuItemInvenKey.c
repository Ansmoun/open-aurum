// inGameMenuItemInvenKey @ 0004543c

void inGameMenuItemInvenKey(void)

{
  char cVar1;
  int *piVar2;
  byte *pbVar3;
  byte bVar4;
  uint uVar5;
  undefined1 *puVar6;
  char cVar7;
  undefined4 in_r3;
  int iVar8;
  int iVar9;
  int iVar10;
  char *pcVar11;
  
  iVar9 = DAT_000456d4 + 0x45446;
  pcVar11 = *(char **)(iVar9 + DAT_000456d8);
  cVar1 = *pcVar11;
  if (cVar1 == '\x01') {
    uVar5 = (int)(((uint)((int)**(char **)(iVar9 + DAT_000456e4) >> 0x1f) >> 0x1e) +
                 (int)**(char **)(iVar9 + DAT_000456e4)) >> 2 & 0xff;
    iVar10 = DAT_000456e8;
LAB_000454a4:
    iVar10 = *(int *)(iVar9 + iVar10);
  }
  else {
    if (cVar1 == '\x02') {
      uVar5 = (int)(((uint)((int)**(char **)(iVar9 + DAT_000456ec) >> 0x1f) >> 0x1e) +
                   (int)**(char **)(iVar9 + DAT_000456ec)) >> 2 & 0xff;
      iVar10 = DAT_000456f0;
      goto LAB_000454a4;
    }
    if (cVar1 == '\0') {
      uVar5 = (int)(((uint)((int)**(char **)(iVar9 + DAT_000456dc) >> 0x1f) >> 0x1e) +
                   (int)**(char **)(iVar9 + DAT_000456dc)) >> 2 & 0xff;
      iVar10 = DAT_000456e0;
      goto LAB_000454a4;
    }
    uVar5 = 0;
    iVar10 = 0;
  }
  piVar2 = *(int **)(iVar9 + DAT_000456f4);
  iVar8 = *piVar2;
  if (iVar8 == 1) {
    buttonInfoWindowKey();
    return;
  }
  if ((iVar8 != 2) && (iVar8 != 0)) {
    return;
  }
  if (**(char **)(iVar9 + DAT_000456f8) == '\0') {
    return;
  }
  *piVar2 = 0;
  iVar8 = **(int **)(iVar9 + DAT_000456fc);
  if (iVar8 == 0x2a) {
    cVar1 = **(char **)(iVar9 + DAT_00045704);
    if (cVar1 < '\x10') {
      return;
    }
    **(char **)(iVar9 + DAT_00045704) = cVar1 + -0x10;
    return;
  }
  if (iVar8 < 0x2b) {
    if (iVar8 == -3) {
LAB_00045586:
      if (**(char **)(iVar9 + DAT_00045700) != '\x01') {
        return;
      }
      pbVar3 = *(byte **)(iVar9 + DAT_00045704);
      bVar4 = *pbVar3;
      if (bVar4 != 0 && -1 < (int)((uint)bVar4 * 0x1000000)) {
        bVar4 = bVar4 - 1;
LAB_000455a4:
        *pbVar3 = bVar4;
      }
      goto LAB_000455a6;
    }
    if (iVar8 < -2) {
      if (iVar8 == -5) {
LAB_000455f4:
        if (**(char **)(iVar9 + DAT_00045700) != '\x01') {
          return;
        }
        pcVar11 = *(char **)(iVar9 + DAT_00045704);
        cVar1 = *pcVar11;
        **(char **)(iVar9 + DAT_00045710) = cVar1;
        **(char **)(iVar9 + DAT_00045714) = cVar1;
        if (*(short *)(cVar1 * 0x6a + iVar10) < 0) {
          return;
        }
        *piVar2 = 1;
        setButtonInfoIndex(0);
        setDrawItemInfoStartY(0x3e);
        **(int **)(iVar9 + DAT_00045718) = iVar10 + *pcVar11 * 0x6a;
        return;
      }
      if (iVar8 < -4) {
        if (iVar8 != -0x10) {
          return;
        }
        goto LAB_00045640;
      }
LAB_000455b0:
      if (**(char **)(iVar9 + DAT_00045700) != '\x01') {
        return;
      }
      pbVar3 = *(byte **)(iVar9 + DAT_00045704);
      if ((int)(char)*pbVar3 < ((int)(uVar5 << 0x18) >> 0x16) + -1) {
        bVar4 = *pbVar3 + 1;
LAB_000455d6:
        *pbVar3 = bVar4;
      }
    }
    else {
      if (iVar8 == -1) goto LAB_0004553c;
      if (-2 < iVar8) {
        if (iVar8 != 0x23) {
          return;
        }
        if (cVar1 == '\x01') {
          iVar10 = DAT_000456e4;
        }
        else if (cVar1 == '\x02') {
          iVar10 = DAT_000456ec;
        }
        else {
          cVar7 = '\0';
          if (cVar1 != '\0') goto LAB_000456ba;
          iVar10 = DAT_000456dc;
        }
        cVar7 = **(char **)(iVar9 + iVar10);
LAB_000456ba:
        cVar1 = **(char **)(iVar9 + DAT_00045704);
        if ((int)cVar1 < cVar7 + -0x10) {
          **(char **)(iVar9 + DAT_00045704) = cVar1 + '\x10';
          return;
        }
        return;
      }
LAB_0004555e:
      if (**(char **)(iVar9 + DAT_00045700) != '\x01') {
        return;
      }
      pbVar3 = *(byte **)(iVar9 + DAT_00045704);
      bVar4 = *pbVar3 + 4;
      if ((int)(char)*pbVar3 < ((int)(uVar5 << 0x18) >> 0x16) + -4) goto LAB_000455d6;
    }
    bVar4 = *pbVar3;
    puVar6 = *(undefined1 **)(iVar9 + DAT_00045708);
  }
  else {
    if (iVar8 == 0x33) {
      if (cVar1 == '\x01') {
        cVar7 = '\x02';
LAB_0004566e:
        *pcVar11 = cVar7;
      }
      else if (cVar1 == '\x02') {
        *pcVar11 = '\0';
      }
      else {
        cVar7 = '\x01';
        if (cVar1 == '\0') goto LAB_0004566e;
      }
      uVar5 = 0;
      **(undefined1 **)(iVar9 + DAT_00045704) = 0;
      puVar6 = *(undefined1 **)(iVar9 + DAT_00045708);
      goto LAB_00045680;
    }
    if (0x33 < iVar8) {
      if (iVar8 == 0x35) goto LAB_000455f4;
      if (0x34 < iVar8) {
        if (iVar8 != 0x36) {
          if (iVar8 != 0x38) {
            return;
          }
          goto LAB_0004555e;
        }
        goto LAB_000455b0;
      }
      goto LAB_00045586;
    }
    if (iVar8 == 0x31) {
      sortAllItemInven();
      return;
    }
    if (iVar8 < 0x32) {
      if (iVar8 != 0x30) {
        return;
      }
LAB_00045640:
      if (**(char **)(iVar9 + DAT_00045700) == '\x01') {
        changeInGameMenu(0x1c,0,uVar5,1,in_r3);
        play(0x1c,0);
        return;
      }
      return;
    }
LAB_0004553c:
    if (**(char **)(iVar9 + DAT_00045700) != '\x01') {
      return;
    }
    pbVar3 = *(byte **)(iVar9 + DAT_00045704);
    bVar4 = *pbVar3 - 4;
    if ('\x03' < (char)*pbVar3) goto LAB_000455a4;
LAB_000455a6:
    bVar4 = *pbVar3;
    puVar6 = *(undefined1 **)(iVar9 + DAT_00045708);
  }
  uVar5 = DAT_0004570c & (int)(char)bVar4;
  if ((int)uVar5 < 0) {
    uVar5 = (uVar5 - 1 | 0xfffffff0) + 1;
  }
LAB_00045680:
  *puVar6 = (char)uVar5;
  return;
}

