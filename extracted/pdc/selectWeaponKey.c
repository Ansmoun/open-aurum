// selectWeaponKey @ 0004a938

void selectWeaponKey(void)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int *piVar7;
  undefined4 *puVar8;
  
  iVar1 = DAT_0004aa5c;
  iVar6 = DAT_0004aa4c + 0x4a942;
  if (**(char **)(iVar6 + DAT_0004aa50) == '\0') {
    return;
  }
  iVar4 = **(int **)(iVar6 + DAT_0004aa54);
  if (iVar4 == -3) {
LAB_0004a97e:
    pcVar5 = *(char **)(iVar6 + DAT_0004aa58);
    cVar3 = '\x02';
    if (*pcVar5 != '\0') {
      cVar3 = *pcVar5 + -1;
    }
LAB_0004a9a0:
    *pcVar5 = cVar3;
    **(char **)(iVar6 + iVar1) = cVar3;
    loadDialogHeadImg();
    piVar7 = *(int **)(iVar6 + DAT_0004aa60);
    if ((char *)*piVar7 != (char *)0x0) {
      deleteUnit(0,(int)*(char *)*piVar7);
      *piVar7 = 0;
    }
    iVar1 = addNewUnit(*pcVar5 * 6,0);
    *piVar7 = iVar1;
    *(undefined1 *)(iVar1 + 0xc9) = 0;
    *(undefined1 *)(iVar1 + 0x82) = 0;
    return;
  }
  if (iVar4 < -2) {
    if (iVar4 != -5) {
      if (-5 < iVar4) {
LAB_0004a98e:
        pcVar5 = *(char **)(iVar6 + DAT_0004aa58);
        cVar3 = '\0';
        if (*pcVar5 != '\x02') {
          cVar3 = *pcVar5 + '\x01';
        }
        goto LAB_0004a9a0;
      }
      if (iVar4 != -0x10) {
        return;
      }
LAB_0004aa1a:
      **(undefined1 **)(iVar6 + DAT_0004aa5c) = 0;
      freeDialogHeadImg();
      puVar8 = *(undefined4 **)(iVar6 + DAT_0004aa60);
      pcVar5 = (char *)*puVar8;
      if (pcVar5 != (char *)0x0) {
        deleteUnit(0,(int)*pcVar5);
        *puVar8 = 0;
      }
      setGameStatusGameMenu(8);
      uVar2 = 0x1c;
      goto LAB_0004aa44;
    }
  }
  else {
    if (iVar4 == 0x34) goto LAB_0004a97e;
    if (iVar4 < 0x35) {
      if (iVar4 != 0x30) {
        return;
      }
      goto LAB_0004aa1a;
    }
    if (iVar4 != 0x35) {
      if (iVar4 != 0x36) {
        return;
      }
      goto LAB_0004a98e;
    }
  }
  **(undefined1 **)(iVar6 + DAT_0004aa5c) = 0;
  freeDialogHeadImg();
  puVar8 = *(undefined4 **)(iVar6 + DAT_0004aa60);
  pcVar5 = (char *)*puVar8;
  if (pcVar5 != (char *)0x0) {
    deleteUnit(0,(int)*pcVar5);
    *puVar8 = 0;
  }
  **(undefined1 **)(iVar6 + DAT_0004aa64) = **(undefined1 **)(iVar6 + DAT_0004aa58);
  setLoadType(1);
  uVar2 = 0x1b;
LAB_0004aa44:
  play(uVar2,0);
  return;
}

