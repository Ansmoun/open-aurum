// inGameMenuStashTouch @ 0004c808

void inGameMenuStashTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char cVar6;
  undefined1 *puVar7;
  char cVar8;
  int *piVar9;
  char *pcVar10;
  int iVar11;
  short *psVar12;
  uint uVar13;
  int local_2c;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar11 = DAT_0004cb10 + 0x4c81a;
  pcVar5 = *(char **)(iVar11 + DAT_0004cb14);
  cVar8 = *pcVar5;
  if (cVar8 == '\x01') {
    iVar2 = DAT_0004cb18;
LAB_0004c83c:
    psVar12 = *(short **)(iVar11 + iVar2);
  }
  else {
    if (cVar8 == '\x02') {
      iVar2 = DAT_0004cb1c;
      goto LAB_0004c83c;
    }
    psVar12 = (short *)0x0;
    if (cVar8 == '\0') {
      iVar2 = DAT_0004cb20;
      goto LAB_0004c83c;
    }
  }
  iVar2 = readyTouchPress();
  if (iVar2 != 0) {
    return;
  }
  piVar9 = *(int **)(iVar11 + DAT_0004cb24);
  iVar2 = *piVar9;
  iVar3 = closePointToRect(*puVar1,puVar1[1],iVar2 + -0x55,0,0x50,0x1e);
  pcVar10 = *(char **)(iVar11 + DAT_0004cb28);
  if (iVar3 != 0) {
    **(undefined1 **)(iVar11 + DAT_0004cb2c) = 0;
    *pcVar10 = '\x02';
    **(undefined1 **)(iVar11 + DAT_0004cb30) = 0;
    **(undefined1 **)(iVar11 + DAT_0004cb34) = 0;
    **(undefined1 **)(iVar11 + DAT_0004cb38) = 0;
    **(undefined1 **)(iVar11 + DAT_0004cb3c) = 0;
    if (**(short **)(iVar11 + DAT_0004cb40) < 0) {
      return;
    }
    **(undefined4 **)(iVar11 + DAT_0004cb44) = *(short **)(iVar11 + DAT_0004cb40);
    **(undefined4 **)(iVar11 + DAT_0004cb48) = 1;
    goto LAB_0004ca68;
  }
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar2 + 5,0,0x50,0x1e);
  if (iVar2 == 0) {
    if (*pcVar10 == '\x01') {
      local_2c = 0x72;
      cVar8 = '\0';
      do {
        iVar4 = closePointToRect(*puVar1,puVar1[1],local_2c,0x1b,0x28,0x28);
        iVar3 = DAT_0004cb1c;
        iVar2 = DAT_0004cb18;
        if (iVar4 != 0) {
          if (cVar8 == '\x01') {
            *pcVar5 = '\x01';
          }
          else if (cVar8 == '\x02') {
            *pcVar5 = '\x02';
            iVar2 = iVar3;
          }
          else {
            *pcVar5 = '\0';
            iVar2 = DAT_0004cb20;
          }
          iVar3 = DAT_0004cb38;
          psVar12 = *(short **)(iVar11 + iVar2);
          pcVar5 = *(char **)(iVar11 + DAT_0004cb30);
          *pcVar5 = '\0';
          **(undefined1 **)(iVar11 + iVar3) = 0;
          if (*psVar12 < 0) {
            return;
          }
          **(undefined4 **)(iVar11 + DAT_0004cb48) = 1;
          setButtonInfoIndex();
          setDrawItemInfoStartY2(0x3e);
          **(undefined4 **)(iVar11 + DAT_0004cb44) = psVar12 + *pcVar5 * 0x35;
          return;
        }
        cVar8 = cVar8 + '\x01';
        local_2c = local_2c + 0x2d;
      } while (cVar8 != '\x03');
    }
    if (*pcVar10 == '\x01') {
      uVar13 = 0;
      do {
        iVar2 = closePointToRect(*puVar1,puVar1[1],(uVar13 & 3) * 0x32 + 0x21,
                                 ((int)(uVar13 << 0x18) >> 0x1a) * 0x28 + 0x65,0x23,0x23);
        if (iVar2 != 0) {
          **(char **)(iVar11 + DAT_0004cb38) = (char)uVar13;
          iVar2 = (int)**(char **)(iVar11 + DAT_0004cb30);
          cVar8 = (char)uVar13 +
                  (char)((int)(((uint)(iVar2 >> 0x1f) >> 0x1c) + iVar2) >> 4) * '\x10';
          **(char **)(iVar11 + DAT_0004cb30) = cVar8;
          if (psVar12[cVar8 * 0x35] < 0) {
            return;
          }
          **(undefined4 **)(iVar11 + DAT_0004cb44) = psVar12 + cVar8 * 0x35;
          goto LAB_0004ca5e;
        }
        uVar13 = uVar13 + 1 & 0xff;
      } while (uVar13 != 0x10);
    }
    else if (*pcVar10 == '\x02') {
      uVar13 = 0;
      do {
        iVar2 = closePointToRect(*puVar1,puVar1[1],(uVar13 & 3) * 0x32 + 0x21,
                                 ((int)(uVar13 << 0x18) >> 0x1a) * 0x28 + 0x65,0x23,0x23);
        if (iVar2 != 0) {
          **(char **)(iVar11 + DAT_0004cb3c) = (char)uVar13;
          pcVar5 = *(char **)(iVar11 + DAT_0004cb34);
          cVar8 = (char)uVar13 +
                  (char)((int)(((uint)((int)*pcVar5 >> 0x1f) >> 0x1c) + (int)*pcVar5) >> 4) * '\x10'
          ;
          goto LAB_0004cbd8;
        }
        uVar13 = uVar13 + 1 & 0xff;
      } while (uVar13 != 0x10);
    }
    iVar2 = closePointToRect(*puVar1,puVar1[1],10,0x1b,0x28,0x28);
    if (iVar2 != 0) {
      sortAllItemInven(1);
      return;
    }
    iVar2 = isPad();
    if (iVar2 == 0) {
      iVar2 = 0x11a;
    }
    else {
      iVar2 = **(int **)(iVar11 + DAT_0004cb4c) + 0x78;
    }
    iVar2 = closePointToRect(*puVar1,puVar1[1],0xb,iVar2 + -0x14,0x28,0x28);
    if (iVar2 == 0) {
      iVar2 = isPad();
      if (iVar2 == 0) {
        iVar2 = 0x11a;
      }
      else {
        iVar2 = **(int **)(iVar11 + DAT_0004cd4c) + 0x78;
      }
      iVar2 = closePointToRect(*puVar1,puVar1[1],0xd1,iVar2 + -0x14,0x28,0x28);
      if (iVar2 == 0) {
        iVar2 = closePointToRect(*puVar1,puVar1[1],**(int **)(iVar11 + DAT_0004cd64) + -0x28,0,0x28,
                                 0x28);
        if (iVar2 != 0) {
          setGamePlayStatus(2);
          play(0x1b,0);
          **(undefined1 **)(iVar11 + DAT_0004cd68) = 2;
          return;
        }
        if (**(int **)(iVar11 + DAT_0004cd40) != 1) {
          return;
        }
        if (*pcVar10 == '\x02') {
          if (*(short *)(**(char **)(iVar11 + DAT_0004cd48) * 0x6a + *(int *)(iVar11 + DAT_0004cd60)
                        ) < 0) {
            return;
          }
          iVar11 = *piVar9;
        }
        else {
          if (psVar12[**(char **)(iVar11 + DAT_0004cd3c) * 0x35] < 0) {
            return;
          }
          iVar11 = *piVar9;
        }
        buttonInfoWindowTouch2(iVar11 + 10,0x1e);
        return;
      }
      if (*pcVar10 != '\x01') {
        if (*pcVar10 != '\x02') {
          return;
        }
        cVar8 = **(char **)(iVar11 + DAT_0004cd48);
        if (**(char **)(iVar11 + DAT_0004cd5c) + -0x10 <= (int)cVar8) {
          return;
        }
        cVar8 = cVar8 + '\x10';
        **(char **)(iVar11 + DAT_0004cd48) = cVar8;
        goto LAB_0004cc9a;
      }
      cVar8 = *pcVar5;
      if (cVar8 == '\x01') {
        iVar2 = DAT_0004cd54;
LAB_0004cc3a:
        cVar6 = **(char **)(iVar11 + iVar2);
      }
      else {
        if (cVar8 == '\x02') {
          iVar2 = DAT_0004cd58;
          goto LAB_0004cc3a;
        }
        cVar6 = '\0';
        if (cVar8 == '\0') {
          iVar2 = DAT_0004cd50;
          goto LAB_0004cc3a;
        }
      }
      pcVar5 = *(char **)(iVar11 + DAT_0004cd3c);
      if (cVar6 + -0x10 <= (int)*pcVar5) {
        return;
      }
      cVar8 = *pcVar5 + '\x10';
      *pcVar5 = cVar8;
      if (psVar12[cVar8 * 0x35] < 0) {
        return;
      }
      **(undefined4 **)(iVar11 + DAT_0004cd40) = 1;
    }
    else {
      if (*pcVar10 != '\x01') {
        if (*pcVar10 != '\x02') {
          return;
        }
        pcVar5 = *(char **)(iVar11 + DAT_0004cd48);
        if (*pcVar5 < '\x10') {
          return;
        }
        cVar8 = *pcVar5 + -0x10;
LAB_0004cbd8:
        *pcVar5 = cVar8;
LAB_0004cc9a:
        if (*(short *)(cVar8 * 0x6a + *(int *)(iVar11 + DAT_0004cd60)) < 0) {
          return;
        }
        **(int **)(iVar11 + DAT_0004cd44) = cVar8 * 0x6a + *(int *)(iVar11 + DAT_0004cd60);
LAB_0004ca5e:
        **(undefined4 **)(iVar11 + DAT_0004cb48) = 1;
LAB_0004ca68:
        setButtonInfoIndex(0);
        setDrawItemInfoStartY2(0x3e);
        return;
      }
      pcVar5 = *(char **)(iVar11 + DAT_0004cd3c);
      if (*pcVar5 < '\x10') {
        return;
      }
      cVar8 = *pcVar5 + -0x10;
      *pcVar5 = cVar8;
      if (psVar12[cVar8 * 0x35] < 0) {
        return;
      }
      **(undefined4 **)(iVar11 + DAT_0004cd40) = 1;
    }
    setButtonInfoIndex(0);
    setDrawItemInfoStartY2(0x3e);
    puVar1 = *(undefined4 **)(iVar11 + DAT_0004cd44);
    psVar12 = psVar12 + *pcVar5 * 0x35;
    goto LAB_0004cbbc;
  }
  puVar7 = *(undefined1 **)(iVar11 + DAT_0004cb2c);
  *pcVar10 = '\x01';
  *puVar7 = 1;
  iVar2 = DAT_0004cb34;
  pcVar10 = *(char **)(iVar11 + DAT_0004cb30);
  *pcVar10 = '\0';
  **(undefined1 **)(iVar11 + iVar2) = 0;
  **(undefined1 **)(iVar11 + DAT_0004cb38) = 0;
  **(undefined1 **)(iVar11 + DAT_0004cb3c) = 0;
  cVar8 = *pcVar5;
  if (cVar8 == '\x01') {
    iVar2 = DAT_0004cb18;
LAB_0004c91c:
    psVar12 = *(short **)(iVar11 + iVar2);
  }
  else {
    if (cVar8 == '\x02') {
      iVar2 = DAT_0004cb1c;
      goto LAB_0004c91c;
    }
    if (cVar8 == '\0') {
      iVar2 = DAT_0004cb20;
      goto LAB_0004c91c;
    }
  }
  if (*psVar12 < 0) {
    return;
  }
  **(undefined4 **)(iVar11 + DAT_0004cb48) = 1;
  setButtonInfoIndex(0);
  setDrawItemInfoStartY2(0x3e);
  puVar1 = *(undefined4 **)(iVar11 + DAT_0004cb44);
  psVar12 = psVar12 + *pcVar10 * 0x35;
LAB_0004cbbc:
  *puVar1 = psVar12;
  return;
}

