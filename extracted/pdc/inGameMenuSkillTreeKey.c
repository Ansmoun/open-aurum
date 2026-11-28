// inGameMenuSkillTreeKey @ 000451fc

undefined8 inGameMenuSkillTreeKey(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  undefined4 uVar2;
  byte bVar3;
  char cVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  byte *pbVar8;
  uint uVar9;
  int iVar10;
  int *piVar11;
  
  iVar7 = DAT_00045414;
  iVar10 = DAT_00045408 + 0x45206;
  piVar11 = *(int **)(iVar10 + DAT_0004540c);
  iVar6 = *piVar11;
  if (iVar6 == 1) {
    buttonInfoWindowKey();
    goto LAB_00045404;
  }
  if (((iVar6 != 2) && (iVar6 != 0)) || (**(char **)(iVar10 + DAT_00045410) == '\0'))
  goto LAB_00045404;
  *piVar11 = 0;
  pcVar5 = *(char **)(iVar10 + iVar7);
  iVar7 = **(int **)(iVar10 + DAT_00045418);
  if (*pcVar5 == '\0') {
    if (iVar7 == 0x30) goto LAB_000453d0;
    if (iVar7 < 0x31) {
      if (iVar7 != -5) {
        if (-5 < iVar7) {
          if (iVar7 == -2) {
LAB_0004528c:
            pbVar8 = *(byte **)(iVar10 + DAT_0004541c);
            bVar3 = *pbVar8 + 1;
            if ('\x04' < (char)*pbVar8) goto LAB_00045404;
            goto LAB_00045402;
          }
          if (iVar7 != -1) goto LAB_00045404;
LAB_0004527a:
          pbVar8 = *(byte **)(iVar10 + DAT_0004541c);
          bVar1 = *pbVar8;
          bVar3 = bVar1 - 1;
          if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) goto LAB_00045404;
LAB_00045402:
          *pbVar8 = bVar3;
          goto LAB_00045404;
        }
        if (iVar7 != -0x10) goto LAB_00045404;
        goto LAB_000453d0;
      }
    }
    else {
      if (iVar7 == 0x33) {
        *pcVar5 = '\x01';
        **(undefined1 **)(iVar10 + DAT_0004541c) = 0;
        goto LAB_00045404;
      }
      if (iVar7 < 0x34) {
        if (iVar7 != 0x32) goto LAB_00045404;
        goto LAB_0004527a;
      }
      if (iVar7 != 0x35) {
        if (iVar7 != 0x38) goto LAB_00045404;
        goto LAB_0004528c;
      }
    }
    bVar3 = *(byte *)(*(int *)(iVar10 + DAT_00045420) + (int)**(char **)(iVar10 + DAT_0004541c));
    if ((int)((uint)bVar3 << 0x18) < 0) {
      iVar7 = DAT_00045424 + 0x452c0;
LAB_000452d8:
      param_2 = 1;
      param_1 = 0xffffffff;
      setPopupInfo(0,0xffffffff,iVar7,DAT_0004542c,0xffffffff,1,param_3);
    }
    else {
      if (bVar3 == 0) {
        iVar7 = DAT_00045428 + 0x452d6;
        goto LAB_000452d8;
      }
      **(undefined1 **)(iVar10 + DAT_00045430) = 3;
      setPopupType(0x16);
    }
LAB_000453cc:
    uVar2 = 0x1b;
  }
  else {
    if (iVar7 != 0x30) {
      if (iVar7 < 0x31) {
        if (iVar7 != -4) {
          if (-4 < iVar7) {
            if (iVar7 == -2) {
LAB_00045354:
              pbVar8 = *(byte **)(iVar10 + DAT_0004541c);
              bVar3 = *pbVar8 + 4;
              if ('\v' < (char)*pbVar8) goto LAB_00045404;
              goto LAB_00045402;
            }
            if (-3 < iVar7) {
              if (iVar7 != -1) goto LAB_00045404;
              goto LAB_00045342;
            }
            goto LAB_00045366;
          }
          if (iVar7 == -0x10) goto LAB_000453d0;
          if (iVar7 != -5) goto LAB_00045404;
LAB_000453b2:
          if (0x7f < **(byte **)(iVar10 + DAT_00045438)) goto LAB_00045404;
          *piVar11 = 1;
          setButtonInfoIndex(0);
          setDrawItemInfoStartY(0x3e);
          goto LAB_000453cc;
        }
LAB_0004538a:
        pcVar5 = *(char **)(iVar10 + DAT_0004541c);
        uVar9 = (int)*pcVar5 & DAT_00045434;
        if ((int)uVar9 < 0) {
          uVar9 = (uVar9 - 1 | 0xfffffffc) + 1;
        }
        if ((char)uVar9 == '\x03') goto LAB_00045404;
        cVar4 = *pcVar5 + '\x01';
      }
      else {
        if (iVar7 != 0x34) {
          if (iVar7 < 0x35) {
            if (iVar7 == 0x32) {
LAB_00045342:
              pbVar8 = *(byte **)(iVar10 + DAT_0004541c);
              bVar3 = *pbVar8 - 4;
              if ((char)*pbVar8 < '\x04') goto LAB_00045404;
            }
            else {
              if (iVar7 != 0x33) goto LAB_00045404;
              cVar4 = *pcVar5 + '\x01';
              *pcVar5 = cVar4;
              if ('\x02' < cVar4) {
                *pcVar5 = '\0';
              }
              bVar3 = 0;
              pbVar8 = *(byte **)(iVar10 + DAT_0004541c);
            }
            goto LAB_00045402;
          }
          if (iVar7 != 0x36) {
            if (0x35 < iVar7) {
              if (iVar7 != 0x38) goto LAB_00045404;
              goto LAB_00045354;
            }
            goto LAB_000453b2;
          }
          goto LAB_0004538a;
        }
LAB_00045366:
        pcVar5 = *(char **)(iVar10 + DAT_0004541c);
        uVar9 = (int)*pcVar5 & DAT_00045434;
        if ((int)uVar9 < 0) {
          uVar9 = (uVar9 - 1 | 0xfffffffc) + 1;
        }
        cVar4 = *pcVar5 + -1;
        if ((int)(uVar9 * 0x1000000) < 1) goto LAB_00045404;
      }
      *pcVar5 = cVar4;
      goto LAB_00045404;
    }
LAB_000453d0:
    changeInGameMenu(0x1c,0);
    uVar2 = 0x1c;
    **(undefined1 **)(iVar10 + DAT_0004541c) = 3;
  }
  play(uVar2,0);
LAB_00045404:
  return CONCAT44(param_2,param_1);
}

