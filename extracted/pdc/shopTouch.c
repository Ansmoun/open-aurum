// shopTouch @ 00047510

void shopTouch(void)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  char cVar7;
  char cVar8;
  int *piVar9;
  char *pcVar10;
  int iVar11;
  short *psVar12;
  uint uVar13;
  int local_28;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar11 = DAT_000477d8 + 0x47522;
  pcVar5 = *(char **)(iVar11 + DAT_000477dc);
  cVar8 = *pcVar5;
  if (cVar8 == '\x01') {
    iVar3 = DAT_000477e0;
LAB_00047546:
    local_28 = *(int *)(iVar11 + iVar3);
  }
  else {
    if (cVar8 == '\x02') {
      iVar3 = DAT_000477e4;
      goto LAB_00047546;
    }
    if (cVar8 == '\0') {
      iVar3 = DAT_000477e8;
      goto LAB_00047546;
    }
    local_28 = 0;
  }
  iVar3 = readyTouchPress();
  if (iVar3 != 0) {
    return;
  }
  piVar9 = *(int **)(iVar11 + DAT_000477ec);
  iVar6 = *piVar9;
  iVar4 = closePointToRect(*puVar2,puVar2[1],iVar6 + -0x55,0,0x50,0x1e);
  iVar3 = DAT_000477f4;
  pcVar10 = *(char **)(iVar11 + DAT_000477f0);
  if (iVar4 != 0) {
    *pcVar10 = '\x01';
    **(undefined1 **)(iVar11 + iVar3) = 2;
    **(undefined1 **)(iVar11 + DAT_000477f8) = 0;
    **(undefined1 **)(iVar11 + DAT_000477fc) = 0;
    **(undefined1 **)(iVar11 + DAT_00047800) = 0;
    **(undefined1 **)(iVar11 + DAT_00047804) = 0;
    if (**(char **)(iVar11 + DAT_00047808) == '\x03') {
      if (**(char **)(iVar11 + DAT_0004780c) < '\x01') {
        return;
      }
      **(undefined4 **)(iVar11 + DAT_00047810) = 1;
      puVar2 = *(undefined4 **)(iVar11 + DAT_00047814);
      iVar3 = DAT_00047818;
    }
    else {
      if (**(char **)(iVar11 + DAT_00047808) != '\x04') {
        **(undefined4 **)(iVar11 + DAT_00047828) = **(undefined4 **)(iVar11 + DAT_00047824);
        if (**(char **)(iVar11 + DAT_0004782c) < '\x01') {
          return;
        }
        **(undefined4 **)(iVar11 + DAT_00047810) = 1;
        goto LAB_000475fa;
      }
      if (**(char **)(iVar11 + DAT_0004781c) < '\x01') {
        return;
      }
      **(undefined4 **)(iVar11 + DAT_00047810) = 1;
      puVar2 = *(undefined4 **)(iVar11 + DAT_00047814);
      iVar3 = DAT_00047820;
    }
    *puVar2 = *(undefined4 *)(iVar11 + iVar3);
LAB_000475fa:
    setButtonInfoIndex(0);
    setDrawItemInfoStartY2(0x3e);
    return;
  }
  iVar4 = closePointToRect(*puVar2,puVar2[1],iVar6 + 5,0,0x50,0x1e);
  iVar3 = DAT_000477f4;
  if (iVar4 != 0) {
    *pcVar10 = '\0';
    **(undefined1 **)(iVar11 + iVar3) = 1;
    **(undefined1 **)(iVar11 + DAT_00047830) = 0;
    **(undefined1 **)(iVar11 + DAT_00047834) = 0;
    **(undefined1 **)(iVar11 + DAT_00047838) = 0;
    **(undefined1 **)(iVar11 + DAT_000477f8) = 0;
    if (**(short **)(iVar11 + DAT_000477e8) < 0) {
      return;
    }
    **(undefined4 **)(iVar11 + DAT_00047814) = *(short **)(iVar11 + DAT_000477e8);
    **(undefined4 **)(iVar11 + DAT_00047810) = 1;
    goto LAB_000475fa;
  }
  if (*pcVar10 == '\0') {
    iVar3 = 0x72;
    cVar8 = '\0';
    do {
      iVar4 = closePointToRect(*puVar2,puVar2[1],iVar3,0x1b,0x28,0x28);
      if (iVar4 != 0) {
        if (cVar8 == '\x01') {
          *pcVar5 = '\x01';
          iVar3 = DAT_000477e0;
        }
        else if (cVar8 == '\x02') {
          *pcVar5 = '\x02';
          iVar3 = DAT_000477e4;
        }
        else {
          *pcVar5 = '\0';
          iVar3 = DAT_000477e8;
        }
        iVar4 = DAT_00047838;
        psVar12 = *(short **)(iVar11 + iVar3);
        pcVar5 = *(char **)(iVar11 + DAT_00047830);
        *pcVar5 = '\0';
        **(undefined1 **)(iVar11 + iVar4) = 0;
        if (*psVar12 < 0) {
          return;
        }
        **(undefined4 **)(iVar11 + DAT_00047810) = 1;
        setButtonInfoIndex();
        setDrawItemInfoStartY2(0x3e);
        **(undefined4 **)(iVar11 + DAT_00047814) = psVar12 + *pcVar5 * 0x35;
        return;
      }
      cVar8 = cVar8 + '\x01';
      iVar3 = iVar3 + 0x2d;
    } while (cVar8 != '\x03');
    iVar3 = closePointToRect(*puVar2,puVar2[1],10,0x1b,0x28,0x28);
    if (iVar3 != 0) {
      sortAllItemInven(0);
      return;
    }
  }
  pcVar10 = *(char **)(iVar11 + DAT_000477f4);
  if (*pcVar10 == '\x01') {
    uVar13 = 0;
    do {
      iVar3 = closePointToRect(*puVar2,puVar2[1],(uVar13 & 3) * 0x32 + 0x21,
                               ((int)(uVar13 << 0x18) >> 0x1a) * 0x28 + 0x65,0x23,0x23);
      if (iVar3 != 0) {
        **(char **)(iVar11 + DAT_00047838) = (char)uVar13;
        iVar3 = (int)**(char **)(iVar11 + DAT_00047830);
        cVar8 = (char)uVar13 + (char)((int)(((uint)(iVar3 >> 0x1f) >> 0x1c) + iVar3) >> 4) * '\x10';
        **(char **)(iVar11 + DAT_00047830) = cVar8;
        **(char **)(iVar11 + DAT_0004783c) = cVar8;
        **(char **)(iVar11 + DAT_00047840) = cVar8;
        psVar12 = (short *)(local_28 + cVar8 * 0x6a);
        if (*psVar12 < 0) {
          return;
        }
        **(undefined4 **)(iVar11 + DAT_00047810) = 1;
        **(undefined4 **)(iVar11 + DAT_00047814) = psVar12;
        goto LAB_000475fa;
      }
      uVar13 = uVar13 + 1 & 0xff;
    } while (uVar13 != 0x10);
  }
  else if (*pcVar10 == '\x02') {
    uVar13 = 0;
    do {
      iVar4 = (int)(uVar13 << 0x18) >> 0x18;
      iVar3 = closePointToRect(*puVar2,puVar2[1],(uVar13 & 3) * 0x32 + 0x21,
                               ((int)(uVar13 << 0x18) >> 0x1a) * 0x28 + 0x65,0x23,0x23);
      if (iVar3 != 0) {
        uVar1 = (undefined1)uVar13;
        **(undefined1 **)(iVar11 + DAT_00047b0c) = uVar1;
        **(undefined1 **)(iVar11 + DAT_00047b10) = uVar1;
        **(undefined1 **)(iVar11 + DAT_00047b14) = uVar1;
        **(undefined1 **)(iVar11 + DAT_00047b18) = uVar1;
        if (**(char **)(iVar11 + DAT_00047b1c) == '\x03') {
          if (**(char **)(iVar11 + DAT_00047b20) <= iVar4) goto LAB_00047948;
          **(undefined4 **)(iVar11 + DAT_00047b24) = 1;
          piVar9 = *(int **)(iVar11 + DAT_00047b28);
          iVar3 = DAT_00047b2c;
LAB_000478e4:
          *piVar9 = iVar4 * 0x6a + *(int *)(iVar11 + iVar3);
        }
        else {
          if (**(char **)(iVar11 + DAT_00047b1c) == '\x04') {
            if (iVar4 < **(char **)(iVar11 + DAT_00047b30)) {
              **(undefined4 **)(iVar11 + DAT_00047b24) = 1;
              piVar9 = *(int **)(iVar11 + DAT_00047b28);
              iVar3 = DAT_00047b34;
              goto LAB_000478e4;
            }
            goto LAB_00047948;
          }
          **(undefined4 **)(iVar11 + DAT_00047b3c) = **(undefined4 **)(iVar11 + DAT_00047b38);
          if (**(char **)(iVar11 + DAT_00047b40) <= iVar4) goto LAB_00047948;
          **(undefined4 **)(iVar11 + DAT_00047b24) = 1;
        }
        setButtonInfoIndex(0);
        setDrawItemInfoStartY2(0x3e);
        goto LAB_00047948;
      }
      uVar13 = uVar13 + 1 & 0xff;
    } while (uVar13 != 0x10);
  }
  iVar3 = closePointToRect(*puVar2,puVar2[1],**(int **)(iVar11 + DAT_00047b44) + -0x28,0,0x28,0x28);
  if (iVar3 != 0) {
    setGamePlayStatus(2);
LAB_00047948:
    play(0x1b,0);
    return;
  }
  if (*pcVar10 != '\x01') {
LAB_00047a66:
    if (**(int **)(iVar11 + DAT_00047b24) != 1) {
      return;
    }
    if (*pcVar10 == '\x02') {
      if (**(char **)(iVar11 + DAT_00047b1c) == '\x03') {
        if (**(char **)(iVar11 + DAT_00047b20) <= **(char **)(iVar11 + DAT_00047b14)) {
          return;
        }
        iVar11 = *piVar9;
        goto LAB_00047afe;
      }
      if (**(char **)(iVar11 + DAT_00047b1c) != '\x04') {
        if (**(char **)(iVar11 + DAT_00047b40) <= **(char **)(iVar11 + DAT_00047b10)) {
          return;
        }
        iVar11 = *piVar9;
        goto LAB_00047afe;
      }
      if (**(char **)(iVar11 + DAT_00047b30) <= **(char **)(iVar11 + DAT_00047b18)) {
        return;
      }
    }
    else if (*(short *)(**(char **)(iVar11 + DAT_00047b4c) * 0x6a + local_28) < 0) {
      return;
    }
    iVar11 = *piVar9;
LAB_00047afe:
    buttonInfoWindowTouch2(iVar11 + 10,0x1e);
    return;
  }
  iVar3 = isPad();
  if (iVar3 == 0) {
    iVar3 = 0x11a;
  }
  else {
    iVar3 = **(int **)(iVar11 + DAT_00047b48) + 0x78;
  }
  iVar3 = closePointToRect(*puVar2,puVar2[1],0xb,iVar3 + -0x14,0x28,0x28);
  if (iVar3 != 0) {
    if (*pcVar10 != '\x01') {
      return;
    }
    pcVar5 = *(char **)(iVar11 + DAT_00047b4c);
    if (*pcVar5 < '\x10') {
      return;
    }
    cVar8 = *pcVar5 + -0x10;
    *pcVar5 = cVar8;
    if (*(short *)(cVar8 * 0x6a + local_28) < 0) {
      return;
    }
    puVar2 = *(undefined4 **)(iVar11 + DAT_00047b24);
    goto LAB_00047a46;
  }
  iVar3 = isPad();
  if (iVar3 == 0) {
    iVar3 = 0x11a;
  }
  else {
    iVar3 = **(int **)(iVar11 + DAT_00047b48) + 0x78;
  }
  iVar3 = closePointToRect(*puVar2,puVar2[1],0xd1,iVar3 + -0x14,0x28,0x28);
  if (iVar3 == 0) goto LAB_00047a66;
  cVar8 = *pcVar5;
  if (cVar8 == '\x01') {
    iVar3 = DAT_00047b54;
LAB_00047a10:
    cVar7 = **(char **)(iVar11 + iVar3);
  }
  else {
    if (cVar8 == '\x02') {
      iVar3 = DAT_00047b58;
      goto LAB_00047a10;
    }
    cVar7 = '\0';
    if (cVar8 == '\0') {
      iVar3 = DAT_00047b50;
      goto LAB_00047a10;
    }
  }
  pcVar5 = *(char **)(iVar11 + DAT_00047b4c);
  if (cVar7 + -0x10 <= (int)*pcVar5) {
    return;
  }
  cVar8 = *pcVar5 + '\x10';
  *pcVar5 = cVar8;
  if (*(short *)(cVar8 * 0x6a + local_28) < 0) {
    return;
  }
  puVar2 = *(undefined4 **)(iVar11 + DAT_00047b24);
LAB_00047a46:
  *puVar2 = 1;
  setButtonInfoIndex(0);
  setDrawItemInfoStartY2(0x3e);
  **(int **)(iVar11 + DAT_00047b28) = local_28 + *pcVar5 * 0x6a;
  return;
}

