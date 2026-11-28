// inGameMenuStashKey @ 0004c3a4

void inGameMenuStashKey(void)

{
  byte bVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined4 *puVar9;
  char cVar10;
  int iVar11;
  short *psVar12;
  char *pcVar13;
  int *piVar14;
  bool bVar15;
  
  iVar5 = DAT_0004c694;
  iVar8 = DAT_0004c66c + 0x4c3ae;
  pcVar13 = *(char **)(iVar8 + DAT_0004c670);
  cVar10 = *pcVar13;
  if (cVar10 == '\x01') {
    uVar2 = (int)(((uint)((int)**(char **)(iVar8 + DAT_0004c67c) >> 0x1f) >> 0x1e) +
                 (int)**(char **)(iVar8 + DAT_0004c67c)) >> 2 & 0xff;
    iVar11 = DAT_0004c680;
LAB_0004c40c:
    iVar11 = *(int *)(iVar8 + iVar11);
  }
  else {
    if (cVar10 == '\x02') {
      uVar2 = (int)(((uint)((int)**(char **)(iVar8 + DAT_0004c684) >> 0x1f) >> 0x1e) +
                   (int)**(char **)(iVar8 + DAT_0004c684)) >> 2 & 0xff;
      iVar11 = DAT_0004c688;
      goto LAB_0004c40c;
    }
    if (cVar10 == '\0') {
      uVar2 = (int)(((uint)((int)**(char **)(iVar8 + DAT_0004c674) >> 0x1f) >> 0x1e) +
                   (int)**(char **)(iVar8 + DAT_0004c674)) >> 2 & 0xff;
      iVar11 = DAT_0004c678;
      goto LAB_0004c40c;
    }
    uVar2 = 0;
    iVar11 = 0;
  }
  piVar14 = *(int **)(iVar8 + DAT_0004c68c);
  iVar4 = *piVar14;
  if (iVar4 == 1) {
    buttonInfoWindowKey();
    return;
  }
  if ((iVar4 != 2) && (iVar4 != 0)) {
    return;
  }
  if (**(char **)(iVar8 + DAT_0004c690) == '\0') {
    return;
  }
  *piVar14 = 0;
  iVar5 = **(int **)(iVar8 + iVar5);
  if (iVar5 == 0x30) {
LAB_0004c6bc:
    **(undefined1 **)(iVar8 + DAT_0004c7e0) = 0;
    **(undefined1 **)(iVar8 + DAT_0004c7e4) = 0;
    **(undefined1 **)(iVar8 + DAT_0004c7e8) = 0;
    setGameStatusGamePlaying(1);
    setGamePlayStatus(2);
    play(0x1c,0);
    return;
  }
  if (iVar5 < 0x31) {
    if (iVar5 == -3) {
LAB_0004c52a:
      if (**(char **)(iVar8 + DAT_0004c698) == '\x01') {
        pbVar6 = *(byte **)(iVar8 + DAT_0004c69c);
        bVar1 = *pbVar6;
        if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
          bVar1 = bVar1 - 1;
LAB_0004c54e:
          *pbVar6 = bVar1;
        }
LAB_0004c550:
        iVar5 = DAT_0004c6a8;
        goto LAB_0004c566;
      }
      if (**(char **)(iVar8 + DAT_0004c698) != '\x02') {
        return;
      }
      pbVar6 = *(byte **)(iVar8 + DAT_0004c6a0);
      bVar1 = *pbVar6;
      if (bVar1 != 0 && -1 < (int)((uint)bVar1 * 0x1000000)) {
        bVar1 = bVar1 - 1;
LAB_0004c562:
        *pbVar6 = bVar1;
      }
LAB_0004c564:
      iVar5 = DAT_0004c6ac;
LAB_0004c566:
      uVar2 = DAT_0004c6b0 & (int)(char)*pbVar6;
      if ((int)uVar2 < 0) {
        uVar2 = (uVar2 - 1 | 0xfffffff0) + 1;
      }
      **(undefined1 **)(iVar8 + iVar5) = (char)uVar2;
      return;
    }
    if (iVar5 < -2) {
      if (iVar5 == -5) {
LAB_0004c600:
        if (**(char **)(iVar8 + DAT_0004c698) == '\x01') {
          psVar12 = (short *)(iVar11 + **(char **)(iVar8 + DAT_0004c69c) * 0x6a);
          if (*psVar12 < 0) {
            return;
          }
          puVar9 = *(undefined4 **)(iVar8 + DAT_0004c6b4);
          *piVar14 = 1;
          *puVar9 = psVar12;
        }
        else {
          if (**(char **)(iVar8 + DAT_0004c698) != '\x02') {
            return;
          }
          iVar5 = **(char **)(iVar8 + DAT_0004c6a0) * 0x6a;
          if (*(short *)(iVar5 + *(int *)(iVar8 + DAT_0004c6b8)) < 0) {
            return;
          }
          **(int **)(iVar8 + DAT_0004c6b4) = iVar5 + *(int *)(iVar8 + DAT_0004c6b8);
          *piVar14 = 1;
        }
        setButtonInfoIndex(0);
        setDrawItemInfoStartY(0x3e);
        return;
      }
      if (iVar5 < -4) {
        if (iVar5 != -0x10) {
          return;
        }
        goto LAB_0004c6bc;
      }
LAB_0004c582:
      if (**(char **)(iVar8 + DAT_0004c698) == '\x01') {
        pcVar13 = *(char **)(iVar8 + DAT_0004c69c);
        if ((int)*pcVar13 < ((int)(uVar2 << 0x18) >> 0x16) + -1) {
          cVar10 = *pcVar13 + '\x01';
LAB_0004c5ae:
          *pcVar13 = cVar10;
        }
LAB_0004c5b0:
        cVar10 = *pcVar13;
        puVar7 = *(undefined1 **)(iVar8 + DAT_0004c6a8);
        goto LAB_0004c5ec;
      }
      if (**(char **)(iVar8 + DAT_0004c698) != '\x02') {
        return;
      }
      pcVar13 = *(char **)(iVar8 + DAT_0004c6a0);
      if ((int)*pcVar13 <
          ((int)(((uint)((int)**(char **)(iVar8 + DAT_0004c6a4) >> 0x1f) >> 0x1e) +
                (int)**(char **)(iVar8 + DAT_0004c6a4)) >> 2) * 4 + -1) {
        cVar10 = *pcVar13 + '\x01';
LAB_0004c5e0:
        *pcVar13 = cVar10;
      }
LAB_0004c5e2:
      cVar10 = *pcVar13;
      puVar7 = *(undefined1 **)(iVar8 + DAT_0004c6ac);
LAB_0004c5ec:
      uVar2 = DAT_0004c6b0 & (int)cVar10;
      if ((int)uVar2 < 0) {
        uVar2 = (uVar2 - 1 | 0xfffffff0) + 1;
      }
      *puVar7 = (char)uVar2;
      return;
    }
    if (iVar5 == -1) {
LAB_0004c4a4:
      if (**(char **)(iVar8 + DAT_0004c698) == '\x01') {
        pbVar6 = *(byte **)(iVar8 + DAT_0004c69c);
        bVar1 = *pbVar6 - 4;
        if ('\x03' < (char)*pbVar6) goto LAB_0004c54e;
        goto LAB_0004c550;
      }
      if (**(char **)(iVar8 + DAT_0004c698) != '\x02') {
        return;
      }
      pbVar6 = *(byte **)(iVar8 + DAT_0004c6a0);
      bVar1 = *pbVar6 - 4;
      if ('\x03' < (char)*pbVar6) goto LAB_0004c562;
      goto LAB_0004c564;
    }
    if (iVar5 < -1) goto LAB_0004c4de;
    if (iVar5 != 0x23) {
      if (iVar5 != 0x2a) {
        return;
      }
      if (**(char **)(iVar8 + DAT_0004c7f0) == '\x01') {
        iVar5 = DAT_0004c7e4;
      }
      else {
        if (**(char **)(iVar8 + DAT_0004c7f0) != '\x02') {
          return;
        }
        iVar5 = DAT_0004c7e8;
      }
      pcVar13 = *(char **)(iVar8 + iVar5);
      if (*pcVar13 < '\x10') {
        return;
      }
      cVar10 = *pcVar13 + -0x10;
      goto LAB_0004c778;
    }
    if (**(char **)(iVar8 + DAT_0004c7f0) != '\x01') {
      if (**(char **)(iVar8 + DAT_0004c7f0) != '\x02') {
        return;
      }
      pcVar13 = *(char **)(iVar8 + DAT_0004c7e8);
      cVar10 = *pcVar13;
      if (**(char **)(iVar8 + DAT_0004c804) + -0x10 <= (int)cVar10) {
        return;
      }
      goto LAB_0004c7da;
    }
    if (cVar10 == '\x01') {
      iVar5 = DAT_0004c7fc;
LAB_0004c7a2:
      cVar3 = **(char **)(iVar8 + iVar5);
    }
    else {
      if (cVar10 == '\x02') {
        iVar5 = DAT_0004c800;
        goto LAB_0004c7a2;
      }
      cVar3 = '\0';
      if (cVar10 == '\0') {
        iVar5 = DAT_0004c7f8;
        goto LAB_0004c7a2;
      }
    }
    pcVar13 = *(char **)(iVar8 + DAT_0004c7e4);
    cVar10 = *pcVar13;
    if (cVar3 + -0x10 <= (int)cVar10) {
      return;
    }
LAB_0004c7da:
    *pcVar13 = cVar10 + '\x10';
    return;
  }
  if (iVar5 == 0x34) goto LAB_0004c52a;
  if (0x34 < iVar5) {
    if (iVar5 == 0x36) goto LAB_0004c582;
    if (iVar5 < 0x36) goto LAB_0004c600;
    if (iVar5 != 0x38) {
      if (iVar5 == 0x39) {
        bVar15 = **(char **)(iVar8 + DAT_0004c7ec) == '\0';
        **(char **)(iVar8 + DAT_0004c7ec) = bVar15;
        **(char **)(iVar8 + DAT_0004c7f0) = !bVar15 + '\x01';
        **(undefined1 **)(iVar8 + DAT_0004c7e4) = 0;
        **(undefined1 **)(iVar8 + DAT_0004c7e8) = 0;
        **(undefined1 **)(iVar8 + DAT_0004c7e0) = 0;
        **(undefined1 **)(iVar8 + DAT_0004c7f4) = 0;
        return;
      }
      return;
    }
LAB_0004c4de:
    if (**(char **)(iVar8 + DAT_0004c698) == '\x01') {
      pcVar13 = *(char **)(iVar8 + DAT_0004c69c);
      cVar10 = *pcVar13 + '\x04';
      if ((int)*pcVar13 < ((int)(uVar2 << 0x18) >> 0x16) + -4) goto LAB_0004c5ae;
      goto LAB_0004c5b0;
    }
    if (**(char **)(iVar8 + DAT_0004c698) != '\x02') {
      return;
    }
    pcVar13 = *(char **)(iVar8 + DAT_0004c6a0);
    cVar10 = *pcVar13 + '\x04';
    if ((int)*pcVar13 < **(char **)(iVar8 + DAT_0004c6a4) + -4) goto LAB_0004c5e0;
    goto LAB_0004c5e2;
  }
  if (iVar5 == 0x32) goto LAB_0004c4a4;
  if (iVar5 < 0x33) {
    sortAllItemInven(1);
    return;
  }
  if (**(char **)(iVar8 + DAT_0004c7ec) == '\0') {
    return;
  }
  if (cVar10 == '\x01') {
    cVar3 = '\x02';
LAB_0004c708:
    *pcVar13 = cVar3;
  }
  else {
    if (cVar10 == '\x02') {
      cVar3 = '\0';
      goto LAB_0004c708;
    }
    cVar3 = '\x01';
    if (cVar10 == '\0') goto LAB_0004c708;
  }
  cVar10 = '\0';
  **(undefined1 **)(iVar8 + DAT_0004c7e0) = 0;
  pcVar13 = *(char **)(iVar8 + DAT_0004c7e4);
LAB_0004c778:
  *pcVar13 = cVar10;
  return;
}

