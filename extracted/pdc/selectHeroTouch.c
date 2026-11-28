// selectHeroTouch @ 0004a7b0

void selectHeroTouch(void)

{
  undefined4 *puVar1;
  int iVar2;
  byte bVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  char *pcVar9;
  int iVar10;
  byte *pbVar11;
  
  puVar1 = (undefined4 *)getTouchEvent();
  iVar2 = readyTouchPress();
  iVar10 = DAT_0004a91c + 0x4a7c6;
  if (iVar2 != 0) {
    return;
  }
  piVar4 = *(int **)(iVar10 + DAT_0004a920);
  iVar5 = *piVar4;
  iVar6 = **(int **)(iVar10 + DAT_0004a924);
  iVar7 = iVar6 + 0x32;
  iVar2 = closePointToRect(*puVar1,puVar1[1],iVar5 + -0x4b,iVar7,0x28,0x28);
  if (iVar2 == 0) {
    iVar2 = closePointToRect(*puVar1,puVar1[1],iVar5 + -0xf5,iVar7,0x28,0x28);
    if (iVar2 == 0) {
      iVar2 = closePointToRect(*puVar1,puVar1[1],iVar5 + -0xf0,iVar6 + 0x6e,200,0x20);
      if (iVar2 != 0) {
        **(undefined1 **)(iVar10 + DAT_0004a92c) = 0;
        freeDialogHeadImg();
        puVar1 = *(undefined4 **)(iVar10 + DAT_0004a930);
        pcVar9 = (char *)*puVar1;
        if (pcVar9 != (char *)0x0) {
          deleteUnit(0,(int)*pcVar9);
          *puVar1 = 0;
        }
        **(undefined1 **)(iVar10 + DAT_0004a934) = **(undefined1 **)(iVar10 + DAT_0004a928);
        setLoadType(1);
        return;
      }
      iVar2 = closePointToRect(*puVar1,puVar1[1],*piVar4 + -0x1f,0,0x1f,0x1f);
      if (iVar2 == 0) {
        return;
      }
      **(undefined1 **)(iVar10 + DAT_0004a92c) = 0;
      freeDialogHeadImg();
      puVar1 = *(undefined4 **)(iVar10 + DAT_0004a930);
      pcVar9 = (char *)*puVar1;
      if (pcVar9 != (char *)0x0) {
        deleteUnit(0,(int)*pcVar9);
        *puVar1 = 0;
      }
      setGameStatusGameMenu(8);
      play(0x1c,0);
      return;
    }
    pbVar11 = *(byte **)(iVar10 + DAT_0004a928);
    uVar8 = (uint)*pbVar11;
    if (uVar8 == 0 || (int)(uVar8 * 0x1000000) < 0) {
      if (uVar8 != 0) goto LAB_0004a840;
      bVar3 = 2;
    }
    else {
      bVar3 = *pbVar11 - 1;
    }
    *pbVar11 = bVar3;
  }
  else {
    pbVar11 = *(byte **)(iVar10 + DAT_0004a928);
    bVar3 = *pbVar11;
    if ((char)bVar3 < '\x02') {
      *pbVar11 = bVar3 + 1;
    }
    else if (bVar3 == 2) {
      *pbVar11 = 0;
    }
  }
LAB_0004a840:
  **(byte **)(iVar10 + DAT_0004a92c) = *pbVar11;
  loadDialogHeadImg();
  piVar4 = *(int **)(iVar10 + DAT_0004a930);
  if ((char *)*piVar4 != (char *)0x0) {
    deleteUnit(0,(int)*(char *)*piVar4);
    *piVar4 = 0;
  }
  iVar2 = addNewUnit((char)*pbVar11 * 6,0);
  *piVar4 = iVar2;
  *(undefined1 *)(iVar2 + 0xc9) = 0;
  *(undefined1 *)(iVar2 + 0x82) = 0;
  return;
}

