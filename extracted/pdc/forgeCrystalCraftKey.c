// forgeCrystalCraftKey @ 00048720

void forgeCrystalCraftKey(void)

{
  byte bVar1;
  byte *pbVar2;
  char cVar3;
  byte bVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  
  iVar7 = DAT_00048820 + 0x4872a;
  if (**(char **)(iVar7 + DAT_00048824) == '\0') {
    return;
  }
  iVar5 = **(int **)(iVar7 + DAT_00048828);
  if (iVar5 == 0x30) {
LAB_000487fe:
    setGamePlayStatus(4);
    changeInGameMenu(0x1c,0);
    **(undefined1 **)(iVar7 + DAT_00048838) = 4;
    play(0x1c,0);
    return;
  }
  if (iVar5 < 0x31) {
    if (iVar5 != -4) {
      if (iVar5 < -3) {
        if (iVar5 != -0x10) {
          if (iVar5 != -5) {
            return;
          }
LAB_000487f6:
          setPopupType(0x15);
          return;
        }
        goto LAB_000487fe;
      }
      if (iVar5 == -2) goto LAB_000487ac;
      if (-3 < iVar5) {
        if (iVar5 != -1) {
          return;
        }
        goto LAB_0004879a;
      }
      goto LAB_000487c4;
    }
  }
  else {
    if (iVar5 == 0x34) {
LAB_000487c4:
      pbVar2 = *(byte **)(iVar7 + DAT_00048834);
      bVar1 = *pbVar2;
      bVar4 = bVar1 - 6;
      *pbVar2 = bVar4;
      bVar1 = bVar1 + 0x2a;
      if (-1 < (int)((uint)bVar4 << 0x18)) {
        return;
      }
      goto LAB_000487f2;
    }
    if (iVar5 < 0x35) {
      if (iVar5 != 0x32) {
        if (iVar5 == 0x33) {
          **(undefined1 **)(iVar7 + DAT_0004882c) = 0x16;
          **(undefined1 **)(iVar7 + DAT_00048830) = 3;
          checkCraftAlchemy();
          **(undefined1 **)(iVar7 + DAT_00048834) = 0;
          return;
        }
        return;
      }
LAB_0004879a:
      pcVar6 = *(char **)(iVar7 + DAT_00048834);
      cVar3 = '/';
      if (*pcVar6 != '\0') {
        cVar3 = *pcVar6 + -1;
      }
      goto LAB_000487c0;
    }
    if (iVar5 != 0x36) {
      if (iVar5 < 0x36) goto LAB_000487f6;
      if (iVar5 != 0x38) {
        return;
      }
LAB_000487ac:
      pcVar6 = *(char **)(iVar7 + DAT_00048834);
      cVar3 = '\0';
      if (*pcVar6 != '/') {
        cVar3 = *pcVar6 + '\x01';
      }
LAB_000487c0:
      *pcVar6 = cVar3;
      return;
    }
  }
  pbVar2 = *(byte **)(iVar7 + DAT_00048834);
  bVar1 = *pbVar2;
  bVar4 = bVar1 + 6;
  *pbVar2 = bVar4;
  if ((char)bVar4 < '0') {
    return;
  }
  bVar1 = bVar1 - 0x2a;
LAB_000487f2:
  *pbVar2 = bVar1;
  return;
}

