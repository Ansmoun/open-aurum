// shopKey @ 00046f00

void shopKey(void)

{
  undefined4 uVar1;
  int *piVar2;
  byte bVar3;
  undefined1 uVar4;
  char cVar5;
  uint uVar6;
  undefined1 *puVar7;
  char cVar8;
  int iVar9;
  byte *pbVar10;
  int iVar11;
  int iVar12;
  char *pcVar13;
  
  iVar11 = DAT_000471cc + 0x46f0a;
  pcVar13 = *(char **)(iVar11 + DAT_000471d0);
  cVar5 = *pcVar13;
  if (cVar5 == '\x01') {
    uVar6 = (int)(((uint)((int)**(char **)(iVar11 + DAT_000471dc) >> 0x1f) >> 0x1e) +
                 (int)**(char **)(iVar11 + DAT_000471dc)) >> 2 & 0xff;
    iVar12 = DAT_000471e0;
LAB_00046f68:
    iVar12 = *(int *)(iVar11 + iVar12);
  }
  else {
    if (cVar5 == '\x02') {
      uVar6 = (int)(((uint)((int)**(char **)(iVar11 + DAT_000471e4) >> 0x1f) >> 0x1e) +
                   (int)**(char **)(iVar11 + DAT_000471e4)) >> 2 & 0xff;
      iVar12 = DAT_000471e8;
      goto LAB_00046f68;
    }
    if (cVar5 == '\0') {
      uVar6 = (int)(((uint)((int)**(char **)(iVar11 + DAT_000471d4) >> 0x1f) >> 0x1e) +
                   (int)**(char **)(iVar11 + DAT_000471d4)) >> 2 & 0xff;
      iVar12 = DAT_000471d8;
      goto LAB_00046f68;
    }
    uVar6 = 0;
    iVar12 = 0;
  }
  piVar2 = *(int **)(iVar11 + DAT_000471ec);
  iVar9 = *piVar2;
  if (iVar9 == 1) {
    buttonInfoWindowKey();
    return;
  }
  if ((iVar9 != 2) && (iVar9 != 0)) {
    return;
  }
  if (**(char **)(iVar11 + DAT_000471f0) == '\0') {
    return;
  }
  *piVar2 = 0;
  iVar9 = **(int **)(iVar11 + DAT_000471f4);
  if (iVar9 == 0x30) {
LAB_00047380:
    if (**(char **)(iVar11 + DAT_000474d4) == '\x01') {
      **(undefined1 **)(iVar11 + DAT_000474fc) = 0;
      **(undefined1 **)(iVar11 + DAT_000474d8) = 0;
      **(undefined1 **)(iVar11 + DAT_000474d0) = 0;
      **(undefined1 **)(iVar11 + DAT_000474c8) = 0;
      **(undefined1 **)(iVar11 + DAT_000474cc) = 0;
      setGameStatusGamePlaying(1);
    }
    else {
      if (**(char **)(iVar11 + DAT_000474d4) != '\x02') {
        return;
      }
      **(undefined1 **)(iVar11 + DAT_000474fc) = 0;
      **(undefined1 **)(iVar11 + DAT_000474d8) = 0;
      **(undefined1 **)(iVar11 + DAT_000474d0) = 0;
      **(undefined1 **)(iVar11 + DAT_000474c8) = 0;
      **(undefined1 **)(iVar11 + DAT_000474cc) = 0;
      setGameStatusGamePlaying(1);
    }
    setGamePlayStatus(2);
    uVar1 = 0x1c;
    goto LAB_000473f0;
  }
  if (iVar9 < 0x31) {
    if (iVar9 == -3) {
LAB_000470fc:
      if (**(char **)(iVar11 + DAT_000471fc) != '\x01') {
        if (**(char **)(iVar11 + DAT_000471fc) != '\x02') {
          return;
        }
        pbVar10 = *(byte **)(iVar11 + DAT_00047204);
        if (**(char **)(iVar11 + DAT_00047208) == '\x03') {
          bVar3 = *pbVar10;
          if (bVar3 == 0 || (int)((uint)bVar3 * 0x1000000) < 0) {
            return;
          }
          *pbVar10 = bVar3 - 1;
          iVar12 = DAT_0004720c;
        }
        else if (**(char **)(iVar11 + DAT_00047208) == '\x04') {
          bVar3 = *pbVar10;
          if (bVar3 == 0 || (int)((uint)bVar3 * 0x1000000) < 0) {
            return;
          }
          *pbVar10 = bVar3 - 1;
          iVar12 = DAT_00047210;
        }
        else {
          bVar3 = *pbVar10;
          if (bVar3 == 0 || (int)((uint)bVar3 * 0x1000000) < 0) {
            return;
          }
          *pbVar10 = bVar3 - 1;
          iVar12 = DAT_00047214;
        }
        pcVar13 = *(char **)(iVar11 + iVar12);
        cVar5 = *pcVar13 + -1;
LAB_0004747a:
        *pcVar13 = cVar5;
        return;
      }
      pbVar10 = *(byte **)(iVar11 + DAT_00047200);
      bVar3 = *pbVar10;
      if (bVar3 != 0 && -1 < (int)((uint)bVar3 * 0x1000000)) {
        bVar3 = bVar3 - 1;
LAB_00047120:
        *pbVar10 = bVar3;
      }
LAB_00047122:
      bVar3 = *pbVar10;
      puVar7 = *(undefined1 **)(iVar11 + DAT_00047218);
    }
    else {
      if (iVar9 < -2) {
        if (iVar9 != -5) {
          if (-5 < iVar9) goto LAB_0004717e;
          if (iVar9 != -0x10) {
            return;
          }
          goto LAB_00047380;
        }
LAB_00047278:
        if (**(char **)(iVar11 + DAT_000474d4) == '\x01') {
          pcVar13 = *(char **)(iVar11 + DAT_000474d8);
          if (*(short *)(*pcVar13 * 0x6a + iVar12) < 0) {
            return;
          }
          *piVar2 = 1;
          setButtonInfoIndex(0);
          setDrawItemInfoStartY(0x3e);
          **(int **)(iVar11 + DAT_000474dc) = iVar12 + *pcVar13 * 0x6a;
          return;
        }
        if (**(char **)(iVar11 + DAT_000474d4) != '\x02') {
          return;
        }
        if (**(char **)(iVar11 + DAT_000474c0) == '\x03') {
          pcVar13 = *(char **)(iVar11 + DAT_000474c8);
          if (*pcVar13 < **(char **)(iVar11 + DAT_000474e0)) {
            *piVar2 = 1;
            setButtonInfoIndex(0);
            setDrawItemInfoStartY2(0x3e);
            cVar5 = *pcVar13;
            piVar2 = *(int **)(iVar11 + DAT_000474dc);
            iVar12 = DAT_000474e4;
LAB_0004733e:
            *piVar2 = cVar5 * 0x6a + *(int *)(iVar11 + iVar12);
          }
        }
        else if (**(char **)(iVar11 + DAT_000474c0) == '\x04') {
          pcVar13 = *(char **)(iVar11 + DAT_000474cc);
          if (*pcVar13 < **(char **)(iVar11 + DAT_000474e8)) {
            *piVar2 = 1;
            setButtonInfoIndex(0);
            setDrawItemInfoStartY2(0x3e);
            cVar5 = *pcVar13;
            piVar2 = *(int **)(iVar11 + DAT_000474dc);
            iVar12 = DAT_000474ec;
            goto LAB_0004733e;
          }
        }
        else {
          **(undefined4 **)(iVar11 + DAT_000474f4) = **(undefined4 **)(iVar11 + DAT_000474f0);
          if (**(char **)(iVar11 + DAT_000474d0) < **(char **)(iVar11 + DAT_000474f8)) {
            *piVar2 = 1;
            setButtonInfoIndex(0);
            setDrawItemInfoStartY2(0x3e);
          }
        }
        uVar1 = 0x1b;
LAB_000473f0:
        play(uVar1,0);
        return;
      }
      if (iVar9 == -1) {
LAB_0004700a:
        if (**(char **)(iVar11 + DAT_000471fc) != '\x01') {
          if (**(char **)(iVar11 + DAT_000471fc) != '\x02') {
            return;
          }
          cVar5 = **(char **)(iVar11 + DAT_00047204);
          if ('\x03' < cVar5) {
            **(char **)(iVar11 + DAT_00047204) = cVar5 + -4;
          }
          if (**(char **)(iVar11 + DAT_00047208) == '\x03') {
            iVar12 = DAT_0004720c;
          }
          else if (**(char **)(iVar11 + DAT_00047208) == '\x04') {
            iVar12 = DAT_00047210;
          }
          else {
            iVar12 = DAT_00047214;
          }
          pcVar13 = *(char **)(iVar11 + iVar12);
          cVar5 = *pcVar13 + -4;
          if (*pcVar13 < '\x04') {
            return;
          }
          goto LAB_0004747a;
        }
        pbVar10 = *(byte **)(iVar11 + DAT_00047200);
        bVar3 = *pbVar10 - 4;
        if ('\x03' < (char)*pbVar10) goto LAB_00047120;
        goto LAB_00047122;
      }
      if (-2 < iVar9) {
        if (iVar9 == 0x23) {
          if (**(char **)(iVar11 + DAT_00047500) != '\0') {
            return;
          }
          if (cVar5 == '\x01') {
            iVar12 = DAT_00047508;
          }
          else if (cVar5 == '\x02') {
            iVar12 = DAT_0004750c;
          }
          else {
            cVar8 = '\0';
            if (cVar5 != '\0') goto LAB_000474a4;
            iVar12 = DAT_00047504;
          }
          cVar8 = **(char **)(iVar11 + iVar12);
LAB_000474a4:
          cVar5 = **(char **)(iVar11 + DAT_000474d8);
          if ((int)cVar5 < cVar8 + -0x10) {
            **(char **)(iVar11 + DAT_000474d8) = cVar5 + '\x10';
            return;
          }
          return;
        }
        if (iVar9 != 0x2a) {
          return;
        }
        if (**(char **)(iVar11 + DAT_00047500) != '\0') {
          return;
        }
        pcVar13 = *(char **)(iVar11 + DAT_000474d8);
        if (*pcVar13 < '\x10') {
          return;
        }
        cVar5 = *pcVar13 + -0x10;
        goto LAB_0004747a;
      }
LAB_00047074:
      if (**(char **)(iVar11 + DAT_000471fc) != '\x01') {
        if (**(char **)(iVar11 + DAT_000471fc) != '\x02') {
          return;
        }
        pcVar13 = *(char **)(iVar11 + DAT_00047204);
        if (**(char **)(iVar11 + DAT_00047208) == '\x03') {
          if ('\v' < *pcVar13) {
            return;
          }
          *pcVar13 = *pcVar13 + '\x04';
          iVar12 = DAT_0004720c;
        }
        else if (**(char **)(iVar11 + DAT_00047208) == '\x04') {
          if ('\v' < *pcVar13) {
            return;
          }
          *pcVar13 = *pcVar13 + '\x04';
          iVar12 = DAT_00047210;
        }
        else {
          if ('\v' < *pcVar13) {
            return;
          }
          *pcVar13 = *pcVar13 + '\x04';
          iVar12 = DAT_00047214;
        }
        pcVar13 = *(char **)(iVar11 + iVar12);
        cVar5 = *pcVar13 + '\x04';
        goto LAB_0004747a;
      }
      pbVar10 = *(byte **)(iVar11 + DAT_00047200);
      bVar3 = *pbVar10 + 4;
      if ((int)(char)*pbVar10 < ((int)(uVar6 << 0x18) >> 0x16) + -4) {
LAB_000471aa:
        *pbVar10 = bVar3;
      }
LAB_000471ac:
      bVar3 = *pbVar10;
      puVar7 = *(undefined1 **)(iVar11 + DAT_00047218);
    }
    uVar6 = DAT_0004721c & (int)(char)bVar3;
    if ((int)uVar6 < 0) {
      uVar6 = (uVar6 - 1 | 0xfffffff0) + 1;
    }
    goto LAB_0004745c;
  }
  if (iVar9 == 0x34) goto LAB_000470fc;
  if (iVar9 < 0x35) {
    if (iVar9 == 0x32) goto LAB_0004700a;
    if (iVar9 < 0x33) {
      if (**(char **)(iVar11 + DAT_000471f8) == '\0') {
        sortAllItemInven();
        return;
      }
      return;
    }
    if (**(char **)(iVar11 + DAT_000471f8) != '\0') {
      return;
    }
    if (cVar5 == '\x01') {
      cVar8 = '\x02';
LAB_00047412:
      *pcVar13 = cVar8;
    }
    else {
      if (cVar5 == '\x02') {
        cVar8 = '\0';
        goto LAB_00047412;
      }
      cVar8 = '\x01';
      if (cVar5 == '\0') goto LAB_00047412;
    }
    **(undefined1 **)(iVar11 + DAT_000474d8) = 0;
    iVar12 = DAT_000474fc;
  }
  else {
    if (iVar9 == 0x36) {
LAB_0004717e:
      if (**(char **)(iVar11 + DAT_000471fc) != '\x01') {
        if (**(char **)(iVar11 + DAT_000471fc) != '\x02') {
          return;
        }
        pcVar13 = *(char **)(iVar11 + DAT_000474c4);
        if (**(char **)(iVar11 + DAT_000474c0) == '\x03') {
          if ('\x0e' < *pcVar13) {
            return;
          }
          *pcVar13 = *pcVar13 + '\x01';
          iVar12 = DAT_000474c8;
        }
        else if (**(char **)(iVar11 + DAT_000474c0) == '\x04') {
          if ('\x0e' < *pcVar13) {
            return;
          }
          *pcVar13 = *pcVar13 + '\x01';
          iVar12 = DAT_000474cc;
        }
        else {
          if ('\x0e' < *pcVar13) {
            return;
          }
          *pcVar13 = *pcVar13 + '\x01';
          iVar12 = DAT_000474d0;
        }
        pcVar13 = *(char **)(iVar11 + iVar12);
        cVar5 = *pcVar13 + '\x01';
        goto LAB_0004747a;
      }
      pbVar10 = *(byte **)(iVar11 + DAT_00047200);
      if ((int)(char)*pbVar10 < ((int)(uVar6 << 0x18) >> 0x16) + -1) {
        bVar3 = *pbVar10 + 1;
        goto LAB_000471aa;
      }
      goto LAB_000471ac;
    }
    if (iVar9 < 0x36) goto LAB_00047278;
    if (iVar9 == 0x38) goto LAB_00047074;
    if (iVar9 != 0x39) {
      return;
    }
    pcVar13 = *(char **)(iVar11 + DAT_00047500);
    puVar7 = *(undefined1 **)(iVar11 + DAT_000474d4);
    if (*pcVar13 == '\0') {
      *pcVar13 = '\x01';
      uVar4 = 2;
    }
    else {
      *pcVar13 = '\0';
      uVar4 = 1;
    }
    *puVar7 = uVar4;
    **(undefined1 **)(iVar11 + DAT_000474d8) = 0;
    **(undefined1 **)(iVar11 + DAT_000474fc) = 0;
    iVar12 = DAT_000474c4;
  }
  uVar6 = 0;
  puVar7 = *(undefined1 **)(iVar11 + iVar12);
LAB_0004745c:
  *puVar7 = (char)uVar6;
  return;
}

