// statUpgradeTouch @ 00040cb0

void statUpgradeTouch(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  undefined4 *puVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  int *piVar14;
  int iVar15;
  short *psVar16;
  int local_2c;
  
  puVar8 = (undefined4 *)getTouchEvent();
  iVar15 = DAT_00040e5c + 0x40cc2;
  iVar12 = **(int **)(iVar15 + DAT_00040e60);
  iVar13 = **(int **)(iVar15 + DAT_00040e64);
  iVar9 = readyTouchPress();
  if (iVar9 == 0) {
    local_2c = iVar13 + -0x46;
    iVar9 = 0;
    do {
      iVar10 = closePointToRect(*puVar8,puVar8[1],iVar12 + 0x23,local_2c,0xaa,0x1e);
      if (iVar10 != 0) {
        piVar14 = (int *)(**(int **)(iVar15 + DAT_00040e68) + 0xc0);
        iVar13 = *piVar14;
        if (iVar13 < 1) {
          return;
        }
        if (iVar9 == 2) {
          iVar9 = DAT_00040e78;
        }
        else if (iVar9 == 3) {
          iVar9 = DAT_00040e7c;
        }
        else if (iVar9 == 1) {
          iVar9 = DAT_00040e74;
        }
        else {
          iVar9 = DAT_00040e70;
        }
        sVar1 = **(short **)(iVar15 + iVar9);
        if (DAT_00040e6c < sVar1) {
          return;
        }
        **(short **)(iVar15 + iVar9) = sVar1 + 1;
        *piVar14 = iVar13 + -1;
        resetMyStat();
        uVar11 = 0x1e;
        goto LAB_00040e54;
      }
      iVar9 = iVar9 + 1;
      local_2c = local_2c + 0x26;
    } while (iVar9 != 4);
    iVar13 = iVar13 + 0x50;
    iVar9 = closePointToRect(*puVar8,puVar8[1],iVar12 + 0x21,iVar13,0x50,0x23);
    if (iVar9 == 0) {
      iVar9 = closePointToRect(*puVar8,puVar8[1],iVar12 + 0x7f,iVar13,0x50,0x23);
      if (iVar9 == 0) {
        return;
      }
      piVar14 = (int *)(**(int **)(iVar15 + DAT_00040e68) + 0xc0);
      sVar1 = **(short **)(iVar15 + DAT_00040e80);
      sVar5 = **(short **)(iVar15 + DAT_00040e70);
      iVar9 = *piVar14;
      **(short **)(iVar15 + DAT_00040e70) = sVar1;
      sVar6 = **(short **)(iVar15 + DAT_00040e74);
      sVar2 = **(short **)(iVar15 + DAT_00040e84);
      **(short **)(iVar15 + DAT_00040e74) = sVar2;
      sVar3 = **(short **)(iVar15 + DAT_00040e88);
      sVar7 = **(short **)(iVar15 + DAT_00040e78);
      **(short **)(iVar15 + DAT_00040e78) = sVar3;
      sVar4 = **(short **)(iVar15 + DAT_00040e8c);
      psVar16 = *(short **)(iVar15 + DAT_00040e7c);
      *piVar14 = ((int)sVar5 - (int)sVar1) + iVar9 + ((int)sVar6 - (int)sVar2) +
                 ((int)sVar7 - (int)sVar3) + ((int)*psVar16 - (int)sVar4);
      *psVar16 = sVar4;
      resetMyStat();
      setPopupType(0);
      uVar11 = 0x1c;
    }
    else {
      **(undefined2 **)(iVar15 + DAT_00040e80) = **(undefined2 **)(iVar15 + DAT_00040e70);
      **(undefined2 **)(iVar15 + DAT_00040e84) = **(undefined2 **)(iVar15 + DAT_00040e74);
      **(undefined2 **)(iVar15 + DAT_00040e88) = **(undefined2 **)(iVar15 + DAT_00040e78);
      **(undefined2 **)(iVar15 + DAT_00040e8c) = **(undefined2 **)(iVar15 + DAT_00040e7c);
      setPopupType(0);
      uVar11 = 0x1c;
    }
LAB_00040e54:
    play(uVar11,0);
  }
  return;
}

