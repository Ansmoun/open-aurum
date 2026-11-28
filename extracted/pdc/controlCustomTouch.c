// controlCustomTouch @ 00060248

void controlCustomTouch(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  char cVar9;
  char *pcVar10;
  undefined4 *puVar11;
  int *piVar12;
  int iVar13;
  int iVar14;
  int local_38;
  int local_2c;
  
  piVar1 = (int *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar6 = DAT_0006051c;
  iVar14 = DAT_00060504 + 0x60260;
  pcVar10 = *(char **)(iVar14 + DAT_00060508);
  if (iVar2 == 0) {
    iVar2 = piVar1[1];
    *pcVar10 = '\0';
    iVar6 = closePointToRect(*piVar1,iVar2,**(int **)(iVar14 + iVar6) + -0x1f,0,0x1f,0x1f);
    if (iVar6 != 0) {
      if (**(char **)(iVar14 + DAT_00060520) != '\0') {
        setPopupInfo(0,0xffffffff,DAT_00060524 + 0x602dc,DAT_00060528,0xffffffff,4);
        return;
      }
      changeInGameMenu(7);
      iVar6 = DAT_0006052c;
      goto LAB_000602ee;
    }
    iVar6 = closePointToRect(*piVar1,piVar1[1],0x14,0x14,0x82,0x28);
    if (iVar6 == 0) {
      iVar6 = closePointToRect(*piVar1,piVar1[1],0x96,0x14,0x82,0x28);
      if (iVar6 != 0) {
        pcVar10 = *(char **)(iVar14 + DAT_00060520);
        if (*pcVar10 == '\0') {
          return;
        }
        saveJoypad2File();
        *pcVar10 = '\0';
        return;
      }
      iVar2 = 0x20;
      local_38 = -1;
      iVar6 = 0;
      do {
        iVar4 = closePointToRect(*piVar1,piVar1[1],iVar2,0x4d,0x24,0x24);
        if (iVar4 != 0) {
          local_38 = iVar6;
        }
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + 0x28;
      } while (iVar6 != 6);
      iVar6 = *(int *)(iVar14 + DAT_00060510);
      if (local_38 != -1) {
        **(char **)(iVar14 + DAT_00060534) = (char)local_38;
        *(int *)(iVar6 + **(char **)(iVar14 + DAT_0006050c) * 0xc + 8) = (char)local_38 + -2;
        **(undefined1 **)(iVar14 + DAT_00060520) = 1;
        resetJoyPadTouchdata4iPad();
        return;
      }
      iVar4 = 0;
      local_2c = 0;
      local_38 = 0;
      iVar2 = *(int *)(iVar14 + DAT_00060538);
      do {
        cVar9 = (char)local_38;
        if (cVar9 < '\x02') {
          piVar12 = (int *)(iVar2 + iVar4);
          iVar8 = *piVar12;
          iVar13 = piVar12[1];
          iVar8 = closePointToRect(*piVar1,piVar1[1],*(int *)(iVar6 + local_2c) - iVar8 / 2,
                                   ((int *)(iVar6 + local_2c))[1] - iVar13 / 2,iVar8,iVar13);
          if (iVar8 != 0) {
            **(char **)(iVar14 + DAT_0006050c) = cVar9;
LAB_000604ba:
            iVar2 = iVar6 + local_38 * 0xc;
            iVar6 = *(int *)(iVar6 + local_38 * 0xc);
            iVar4 = *(int *)(iVar2 + 4);
            **(char **)(iVar14 + DAT_00060534) = (char)*(undefined4 *)(iVar2 + 8) + '\x02';
            *pcVar10 = '\x01';
            **(int **)(iVar14 + DAT_00060514) = *piVar1 - iVar6;
            **(int **)(iVar14 + DAT_00060518) = piVar1[1] - iVar4;
            return;
          }
        }
        else {
          puVar7 = (undefined4 *)(iVar2 + iVar4);
          iVar8 = closePointToRect(*piVar1,piVar1[1],*(undefined4 *)(iVar6 + local_2c),
                                   ((undefined4 *)(iVar6 + local_2c))[1],*puVar7,puVar7[1]);
          if (iVar8 != 0) {
            **(char **)(iVar14 + DAT_0006050c) = cVar9;
            goto LAB_000604ba;
          }
        }
        iVar4 = iVar4 + 8;
        local_38 = local_38 + 1;
        local_2c = local_2c + 0xc;
        if (local_38 == 8) {
          return;
        }
      } while( true );
    }
    puVar7 = *(undefined4 **)(iVar14 + DAT_00060530);
    puVar11 = *(undefined4 **)(iVar14 + DAT_00060510);
    uVar3 = puVar7[5];
    *puVar11 = *puVar7;
    uVar5 = puVar7[1];
    puVar11[5] = uVar3;
    uVar3 = puVar7[6];
    puVar11[1] = uVar5;
    uVar5 = puVar7[2];
    puVar11[6] = uVar3;
    puVar11[2] = uVar5;
    puVar11[3] = puVar7[3];
    uVar3 = puVar7[4];
    puVar11[4] = uVar3;
    puVar11[7] = uVar3;
    puVar11[8] = puVar7[8];
    puVar11[9] = puVar7[9];
    puVar11[10] = puVar7[10];
    puVar11[0xb] = puVar7[0xb];
    puVar11[0xc] = puVar7[0xc];
    puVar11[0xd] = puVar7[0xd];
    puVar11[0xe] = puVar7[0xe];
    puVar11[0xf] = puVar7[0xf];
    puVar11[0x10] = puVar7[0x10];
    puVar11[0x11] = puVar7[0x11];
    puVar11[0x12] = puVar7[0x12];
    puVar11[0x13] = puVar7[0x13];
    puVar11[0x14] = puVar7[0x14];
    puVar11[0x15] = puVar7[0x15];
    uVar3 = puVar7[0x17];
    puVar11[0x16] = puVar7[0x16];
    puVar11[0x17] = uVar3;
    resetJoyPadTouchdata4iPad();
  }
  else {
    if (*pcVar10 == '\0') {
      return;
    }
    if (*(char *)((int)piVar1 + 0x11) == '\0') {
      return;
    }
    iVar6 = *(int *)(iVar14 + DAT_00060510);
    iVar2 = **(char **)(iVar14 + DAT_0006050c) * 0xc;
    *(int *)(iVar2 + iVar6) = *piVar1 - **(int **)(iVar14 + DAT_00060514);
    *(int *)(iVar6 + iVar2 + 4) = piVar1[1] - **(int **)(iVar14 + DAT_00060518);
  }
  iVar6 = DAT_00060520;
LAB_000602ee:
  **(undefined1 **)(iVar14 + iVar6) = 1;
  return;
}

