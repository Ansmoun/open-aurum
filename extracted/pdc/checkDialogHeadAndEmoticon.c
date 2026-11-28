// checkDialogHeadAndEmoticon @ 0005a100

void checkDialogHeadAndEmoticon(int param_1)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  char cVar4;
  int *piVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  byte bVar9;
  char *pcVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  int local_5c;
  int local_58;
  int local_4c;
  char acStack_3c [2];
  undefined1 local_3a;
  undefined1 local_38;
  int local_1c;
  
  iVar12 = DAT_0005a410 + 0x5a10e;
  piVar5 = *(int **)(iVar12 + DAT_0005a414);
  local_1c = *piVar5;
  iVar6 = *(int *)(iVar12 + DAT_0005a418);
  sVar1 = *(short *)(param_1 * 2 + iVar6);
  pbVar7 = *(byte **)(iVar12 + DAT_0005a41c);
  if (sVar1 == 0x11) {
    bVar9 = 4;
LAB_0005a160:
    *pbVar7 = bVar9;
  }
  else {
    if (sVar1 < 0x12) {
      if (sVar1 == 0) {
        bVar9 = **(byte **)(iVar12 + DAT_0005a420);
      }
      else {
        if (sVar1 == 0xf) {
          bVar9 = 3;
          goto LAB_0005a158;
        }
LAB_0005a166:
        bVar9 = 0xff;
      }
    }
    else {
      if (sVar1 == 0x14) {
        bVar9 = 6;
LAB_0005a158:
        *pbVar7 = bVar9;
        goto LAB_0005a16c;
      }
      if (sVar1 == 0x15) {
        bVar9 = 7;
        goto LAB_0005a160;
      }
      if (sVar1 != 0x12) goto LAB_0005a166;
      bVar9 = 5;
    }
    *pbVar7 = bVar9;
  }
LAB_0005a16c:
  iVar8 = param_1 * 4;
  iVar13 = *(int *)(iVar12 + DAT_0005a428);
  piVar11 = *(int **)(iVar12 + DAT_0005a42c);
  if (**(char **)(iVar12 + DAT_0005a424) == '\x02') {
    pcVar10 = *(char **)(iVar13 + iVar8);
    *piVar11 = (int)pcVar10;
    memset(acStack_3c,0,0x20);
    strncpy(acStack_3c,pcVar10,9);
    iVar2 = strcmp2(acStack_3c,DAT_0005a430 + 0x5a1ae);
    if (iVar2 == 0) {
      **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
      cVar4 = '\x02';
LAB_0005a1da:
      iVar8 = 0;
      local_5c = 2;
    }
    else {
      iVar2 = strcmp2(acStack_3c,DAT_0005a438 + 0x5a1c8);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        cVar4 = '\x03';
        goto LAB_0005a1da;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a43c + 0x5a1e6);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        cVar4 = '\x04';
        goto LAB_0005a1da;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a440 + 0x5a200);
      if (iVar2 == 0) {
        cVar4 = '\x05';
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        goto LAB_0005a1da;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a444 + 0x5a21c);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        cVar4 = '\x06';
        goto LAB_0005a1da;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a448 + 0x5a236);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        cVar4 = '\b';
        goto LAB_0005a1da;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a44c + 0x5a252);
      if (iVar2 == 0) {
        iVar8 = *(int *)(iVar13 + iVar8);
        *piVar11 = iVar8;
        strncpy(acStack_3c,(char *)(iVar8 + 10),4);
        local_38 = 0;
        iVar8 = strcmp2(acStack_3c,DAT_0005a450 + 0x5a278);
        if (iVar8 == 0) {
          iVar8 = searchUnit((int)*(short *)(iVar6 + param_1 * 2));
        }
        else {
          iVar8 = strcmp2(acStack_3c,DAT_0005a454 + 0x5a294);
          if (iVar8 != 0) {
            cVar4 = -1;
            local_5c = 2;
            goto LAB_0005a306;
          }
          iVar8 = *(int *)(iVar13 + param_1 * 4);
          *piVar11 = iVar8;
          strncpy(acStack_3c,(char *)(iVar8 + 0xf),2);
          local_3a = 0;
          iVar8 = atoi(acStack_3c);
          iVar2 = *(int *)(iVar13 + param_1 * 4);
          *piVar11 = iVar2;
          strncpy(acStack_3c,(char *)(iVar2 + 0x12),2);
          local_3a = 0;
          iVar2 = atoi(acStack_3c);
          iVar8 = searchUnitByPos((int)(short)iVar8,(int)(short)iVar2);
        }
        if (iVar8 != 0) {
          *(undefined1 *)(iVar8 + 200) = 0xff;
        }
        cVar4 = -1;
        local_5c = 2;
      }
      else {
        cVar4 = -100;
        local_5c = 0x9c;
LAB_0005a306:
        iVar8 = 0;
      }
    }
    if (*pbVar7 < 0x80) {
      loadDialogHeadImg();
    }
    if (1 < local_5c - 1U) goto LAB_0005a63e;
    uVar3 = 1;
    if ((local_5c != 2) || (local_4c = (int)cVar4, cVar4 == -1)) goto LAB_0005a654;
    iVar12 = *(int *)(iVar13 + param_1 * 4);
    *piVar11 = iVar12;
    strncpy(acStack_3c,(char *)(iVar12 + 10),4);
    local_38 = 0;
    iVar12 = strcmp2(acStack_3c,DAT_0005a458 + 0x5a368);
    if (iVar12 != 0) {
      iVar6 = DAT_0005a45c + 0x5a378;
      goto LAB_0005a5dc;
    }
LAB_0005a5ca:
    iVar8 = searchUnit((int)*(short *)(iVar6 + param_1 * 2));
LAB_0005a632:
    uVar3 = 0;
    if (iVar8 == 0) goto LAB_0005a654;
    setEmoticionType(iVar8,local_4c);
  }
  else {
    pcVar10 = *(char **)(iVar13 + iVar8);
    *piVar11 = (int)pcVar10;
    memset(acStack_3c,0,0x20);
    strncpy(acStack_3c,pcVar10,9);
    iVar2 = strcmp2(acStack_3c,DAT_0005a460 + 0x5a39e);
    if (iVar2 == 0) {
      cVar4 = '\x02';
      **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
LAB_0005a3d0:
      iVar8 = 0;
      local_58 = 2;
    }
    else {
      iVar2 = strcmp2(acStack_3c,DAT_0005a464 + 0x5a3ba);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        cVar4 = '\x03';
        goto LAB_0005a3d0;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a468 + 0x5a3dc);
      if (iVar2 == 0) {
        cVar4 = '\x04';
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        goto LAB_0005a3d0;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a46c + 0x5a3f6);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a434) = 10;
        cVar4 = '\x05';
        goto LAB_0005a3d0;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a668 + 0x5a478);
      if (iVar2 == 0) {
        **(undefined4 **)(iVar12 + DAT_0005a66c) = 10;
        cVar4 = '\x06';
        goto LAB_0005a3d0;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a670 + 0x5a492);
      if (iVar2 == 0) {
        cVar4 = '\b';
        **(undefined4 **)(iVar12 + DAT_0005a66c) = 10;
        goto LAB_0005a3d0;
      }
      iVar2 = strcmp2(acStack_3c,DAT_0005a674 + 0x5a4b2);
      if (iVar2 == 0) {
        iVar8 = *(int *)(iVar13 + iVar8);
        *piVar11 = iVar8;
        strncpy(acStack_3c,(char *)(iVar8 + 10),4);
        local_38 = 0;
        iVar8 = strcmp2(acStack_3c,DAT_0005a678 + 0x5a4d6);
        if (iVar8 == 0) {
          iVar8 = searchUnit((int)*(short *)(iVar6 + param_1 * 2));
        }
        else {
          iVar8 = strcmp2(acStack_3c,DAT_0005a67c + 0x5a4f4);
          if (iVar8 != 0) {
            cVar4 = -1;
            local_58 = 2;
            goto LAB_0005a566;
          }
          iVar8 = *(int *)(iVar13 + param_1 * 4);
          *piVar11 = iVar8;
          strncpy(acStack_3c,(char *)(iVar8 + 0xf),2);
          local_3a = 0;
          iVar8 = atoi(acStack_3c);
          iVar2 = *(int *)(iVar13 + param_1 * 4);
          *piVar11 = iVar2;
          strncpy(acStack_3c,(char *)(iVar2 + 0x12),2);
          local_3a = 0;
          iVar2 = atoi(acStack_3c);
          iVar8 = searchUnitByPos((int)(short)iVar8,(int)(short)iVar2);
        }
        if (iVar8 != 0) {
          *(undefined1 *)(iVar8 + 200) = 0xff;
        }
        cVar4 = -1;
        local_58 = 2;
      }
      else {
        cVar4 = -100;
        local_58 = 0x9c;
LAB_0005a566:
        iVar8 = 0;
      }
    }
    if (*pbVar7 < 0x80) {
      loadDialogHeadImg();
    }
    if (local_58 - 1U < 2) {
      uVar3 = 1;
      if ((local_58 != 2) || (local_4c = (int)cVar4, cVar4 == -1)) goto LAB_0005a654;
      iVar12 = *(int *)(iVar13 + param_1 * 4);
      *piVar11 = iVar12;
      strncpy(acStack_3c,(char *)(iVar12 + 10),4);
      local_38 = 0;
      iVar12 = strcmp2(acStack_3c,DAT_0005a680 + 0x5a5c2);
      if (iVar12 == 0) goto LAB_0005a5ca;
      iVar6 = DAT_0005a684 + 0x5a5de;
LAB_0005a5dc:
      local_58 = param_1 * 4;
      iVar6 = strcmp2(acStack_3c,iVar6);
      if (iVar6 == 0) {
        iVar6 = *(int *)(iVar13 + local_58);
        *piVar11 = iVar6;
        strncpy(acStack_3c,(char *)(iVar6 + 0xf),2);
        local_3a = 0;
        iVar6 = atoi(acStack_3c);
        iVar12 = *(int *)(iVar13 + local_58);
        *piVar11 = iVar12;
        strncpy(acStack_3c,(char *)(iVar12 + 0x12),2);
        local_3a = 0;
        iVar12 = atoi(acStack_3c);
        iVar8 = searchUnitByPos((int)(short)iVar6,(int)(short)iVar12);
      }
      goto LAB_0005a632;
    }
LAB_0005a63e:
    iVar6 = DAT_0005a688;
    iVar8 = *(int *)(iVar13 + param_1 * 4);
    *piVar11 = iVar8;
    calculTextImage(iVar8,**(undefined4 **)(iVar12 + iVar6),0x2d);
  }
  uVar3 = 0;
LAB_0005a654:
  if (local_1c != *piVar5) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail(uVar3);
  }
  return;
}

