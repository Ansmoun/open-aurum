// forgeEquipCraftKey @ 00048e5c

void forgeEquipCraftKey(void)

{
  char cVar1;
  undefined4 uVar2;
  byte bVar3;
  char *pcVar4;
  byte bVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  
  iVar8 = DAT_00048f70 + 0x48e66;
  if (**(char **)(iVar8 + DAT_00048f74) == '\0') {
    return;
  }
  iVar6 = **(int **)(iVar8 + DAT_00048f78);
  if (iVar6 == 0x30) {
LAB_00048f56:
    changeInGameMenu(0x1c,0);
    uVar2 = 0x1c;
    **(undefined1 **)(iVar8 + DAT_00048f8c) = 4;
LAB_00048f68:
    play(uVar2,0);
    return;
  }
  if (iVar6 < 0x31) {
    if (iVar6 != -4) {
      if (-4 < iVar6) {
        if (iVar6 == -2) {
LAB_00048ee6:
          pcVar4 = *(char **)(iVar8 + DAT_00048f84);
          cVar1 = *pcVar4;
          *pcVar4 = cVar1 + '\x01';
          if ((char)(cVar1 + '\x01') < '#') {
            return;
          }
          *pcVar4 = '\"';
          return;
        }
        if (-3 < iVar6) {
          if (iVar6 != -1) {
            return;
          }
          goto LAB_00048ed4;
        }
        goto LAB_00048f02;
      }
      if (iVar6 != -0x10) {
        if (iVar6 != -5) {
          return;
        }
LAB_00048f34:
        if (0x21 < **(char **)(iVar8 + DAT_00048f84)) {
          return;
        }
        if (*(char *)(*(int *)(iVar8 + DAT_00048f88) + (int)**(char **)(iVar8 + DAT_00048f84)) ==
            '\0') {
          return;
        }
        setPopupType(0x15);
        uVar2 = 0x1b;
        goto LAB_00048f68;
      }
      goto LAB_00048f56;
    }
  }
  else {
    if (iVar6 == 0x34) {
LAB_00048f02:
      pbVar7 = *(byte **)(iVar8 + DAT_00048f84);
      bVar3 = *pbVar7;
      bVar5 = bVar3 - 5;
      *pbVar7 = bVar5;
      bVar3 = bVar3 + 0x1e;
      if (-1 < (int)((uint)bVar5 << 0x18)) {
        return;
      }
      goto LAB_00048f30;
    }
    if (iVar6 < 0x35) {
      if (iVar6 != 0x32) {
        if (iVar6 != 0x33) {
          return;
        }
        **(undefined1 **)(iVar8 + DAT_00048f7c) = 0x16;
        **(undefined1 **)(iVar8 + DAT_00048f80) = 2;
        checkCraftCrystal();
        bVar3 = 0;
        pbVar7 = *(byte **)(iVar8 + DAT_00048f84);
        goto LAB_00048ee2;
      }
LAB_00048ed4:
      pbVar7 = *(byte **)(iVar8 + DAT_00048f84);
      bVar3 = *pbVar7;
      if (bVar3 == 0 || (int)((uint)bVar3 * 0x1000000) < 0) {
        return;
      }
      bVar3 = bVar3 - 1;
LAB_00048ee2:
      *pbVar7 = bVar3;
      return;
    }
    if (iVar6 != 0x36) {
      if (0x35 < iVar6) {
        if (iVar6 != 0x38) {
          return;
        }
        goto LAB_00048ee6;
      }
      goto LAB_00048f34;
    }
  }
  pbVar7 = *(byte **)(iVar8 + DAT_00048f84);
  bVar3 = *pbVar7;
  bVar5 = bVar3 + 5;
  *pbVar7 = bVar5;
  if ((char)bVar5 < '#') {
    return;
  }
  bVar3 = bVar3 - 0x1e;
LAB_00048f30:
  *pbVar7 = bVar3;
  return;
}

