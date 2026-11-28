// inGameMenuEquipItemKey @ 0004571c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000457b6) */
/* WARNING (jumptable): Removing unreachable block (ram,0x000457e2) */
/* WARNING: Removing unreachable block (ram,0x000457b6) */
/* WARNING: Removing unreachable block (ram,0x000457e2) */

void inGameMenuEquipItemKey(void)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  byte bVar4;
  int *piVar5;
  byte *pbVar6;
  undefined4 in_r3;
  int iVar7;
  int iVar8;
  uint uVar9;
  char *pcVar10;
  int iVar11;
  
  iVar8 = DAT_00045910;
  iVar11 = DAT_00045904 + 0x45726;
  piVar5 = *(int **)(iVar11 + DAT_00045908);
  iVar7 = *piVar5;
  if (iVar7 == 1) {
    buttonInfoWindowKey();
    return;
  }
  if ((iVar7 != 2) && (iVar7 != 0)) {
    return;
  }
  if (**(char **)(iVar11 + DAT_0004590c) == '\0') {
    return;
  }
  *piVar5 = 0;
  iVar8 = **(int **)(iVar11 + iVar8);
  if (iVar8 == 0x23) {
    pcVar10 = *(char **)(iVar11 + DAT_00045920);
    if (*pcVar10 == '\x02') {
      *pcVar10 = '\0';
      return;
    }
    *pcVar10 = *pcVar10 + '\x01';
    return;
  }
  if (iVar8 < 0x24) {
    if (iVar8 == -4) {
LAB_00045850:
      pbVar6 = *(byte **)(iVar11 + DAT_00045914);
      bVar1 = *pbVar6;
      if (7 < bVar1) {
        return;
      }
      uVar9 = 1 << (uint)bVar1;
      if ((uVar9 & 0xe0) == 0) {
        if ((uVar9 & 0x18) != 0) {
          *pbVar6 = 4 - (bVar1 == 4);
          return;
        }
        if ((uVar9 & 7) == 0) {
          return;
        }
        if (bVar1 == 2) {
          bVar4 = 0;
          goto LAB_00045892;
        }
      }
      else {
        bVar4 = 5;
        if (bVar1 == 7) goto LAB_00045892;
      }
      bVar4 = bVar1 + 1;
LAB_00045892:
      *pbVar6 = bVar4;
      return;
    }
    if (-4 < iVar8) {
      if (iVar8 == -2) {
LAB_000457d2:
        if ((uint)(int)**(char **)(iVar11 + DAT_00045914) < 8) {
                    /* WARNING: Could not recover jumptable at 0x000457e2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)(&switchD_000457e2::switchdataD_000457e6 +
                    (uint)(&switchD_000457e2::switchdataD_000457e6)
                          [**(char **)(iVar11 + DAT_00045914)] * 2))();
          return;
        }
        return;
      }
      if (-3 < iVar8) {
        if (iVar8 != -1) {
          return;
        }
        goto LAB_000457a6;
      }
      goto LAB_000457fe;
    }
    if (iVar8 != -0x10) {
      if (iVar8 != -5) {
        return;
      }
LAB_00045896:
      pcVar10 = *(char **)(iVar11 + DAT_00045914);
      iVar8 = *(int *)(iVar11 + DAT_00045918);
      if (*(short *)(*pcVar10 * 0x6a + iVar8) < 0) {
        getItemList();
        setPopupType(0xb);
      }
      else {
        *piVar5 = 1;
        setButtonInfoIndex(0);
        setDrawItemInfoStartY(0x3e);
        **(int **)(iVar11 + DAT_0004591c) = *pcVar10 * 0x6a + iVar8;
      }
      uVar3 = 0x1b;
      goto LAB_000458e8;
    }
  }
  else {
    if (iVar8 == 0x34) {
LAB_000457fe:
      pbVar6 = *(byte **)(iVar11 + DAT_00045914);
      bVar1 = *pbVar6;
      uVar9 = (uint)bVar1;
      if (7 < uVar9) {
        return;
      }
      uVar2 = 1 << uVar9;
      if ((uVar2 & 0xe0) == 0) {
        if ((uVar2 & 0x18) != 0) {
          *pbVar6 = 4 - ('\x01' - (bVar1 == 3));
          return;
        }
        if ((uVar2 & 7) == 0) {
          return;
        }
        bVar4 = 2;
        if (uVar9 != 0) {
          bVar4 = bVar1 - 1;
        }
      }
      else {
        bVar4 = 7;
        if (bVar1 != 5) {
          bVar4 = bVar1 - 1;
        }
      }
      *pbVar6 = bVar4;
      return;
    }
    if (0x34 < iVar8) {
      if (iVar8 != 0x36) {
        if (0x35 < iVar8) {
          if (iVar8 != 0x38) {
            return;
          }
          goto LAB_000457d2;
        }
        goto LAB_00045896;
      }
      goto LAB_00045850;
    }
    if (iVar8 != 0x30) {
      if (iVar8 != 0x32) {
        return;
      }
LAB_000457a6:
      if ((uint)(int)**(char **)(iVar11 + DAT_00045914) < 8) {
                    /* WARNING: Could not recover jumptable at 0x000457b6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)(&switchD_000457b6::switchdataD_000457ba +
                  (uint)(&switchD_000457b6::switchdataD_000457ba)
                        [**(char **)(iVar11 + DAT_00045914)] * 2))();
        return;
      }
      return;
    }
  }
  changeInGameMenu(0x1c,0,piVar5,iVar8,in_r3);
  uVar3 = 0x1c;
LAB_000458e8:
  play(uVar3,0);
  return;
}

