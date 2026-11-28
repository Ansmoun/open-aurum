// warpGateKey @ 0004aa68

undefined8 warpGateKey(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  char cVar2;
  undefined4 uVar3;
  byte bVar4;
  char *pcVar5;
  int iVar6;
  byte *pbVar7;
  int iVar8;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar8 = DAT_0004ab90 + 0x4aa72;
  local_10 = param_1;
  local_c = param_2;
  if (**(char **)(iVar8 + DAT_0004ab94) == '\0') goto LAB_0004ab8c;
  iVar6 = **(int **)(iVar8 + DAT_0004ab98);
  if (iVar6 == 0x30) {
LAB_0004aac8:
    setGameStatusGamePlaying(1);
    setGamePlayStatus(2);
    uVar3 = 0x1c;
  }
  else {
    if (iVar6 < 0x31) {
      if (iVar6 == -4) {
LAB_0004ab16:
        pbVar7 = *(byte **)(iVar8 + DAT_0004ab9c);
        if ('\x04' < (char)*pbVar7) goto LAB_0004ab8c;
        bVar4 = *pbVar7 + 5;
LAB_0004ab26:
        *pbVar7 = bVar4;
        goto LAB_0004ab8c;
      }
      if (-4 < iVar6) {
        if (iVar6 != -2) {
          if (-3 < iVar6) {
            if (iVar6 != -1) goto LAB_0004ab8c;
            goto LAB_0004aad8;
          }
          goto LAB_0004ab04;
        }
LAB_0004aae8:
        pcVar5 = *(char **)(iVar8 + DAT_0004ab9c);
        cVar2 = *pcVar5;
        *pcVar5 = cVar2 + '\x01';
        if ('\t' < (char)(cVar2 + '\x01')) {
          *pcVar5 = '\t';
        }
        goto LAB_0004ab8c;
      }
      if (iVar6 == -0x10) goto LAB_0004aac8;
      if (iVar6 != -5) goto LAB_0004ab8c;
    }
    else if (iVar6 != 0x35) {
      if (iVar6 < 0x36) {
        if (iVar6 == 0x32) {
LAB_0004aad8:
          pbVar7 = *(byte **)(iVar8 + DAT_0004ab9c);
          bVar1 = *pbVar7;
          bVar4 = bVar1 - 1;
          if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) goto LAB_0004ab8c;
        }
        else {
          if (iVar6 != 0x34) goto LAB_0004ab8c;
LAB_0004ab04:
          pbVar7 = *(byte **)(iVar8 + DAT_0004ab9c);
          bVar4 = *pbVar7 - 5;
          if ((char)*pbVar7 < '\x05') goto LAB_0004ab8c;
        }
        goto LAB_0004ab26;
      }
      if (iVar6 == 0x38) goto LAB_0004aae8;
      if (iVar6 != 0x84) {
        if (iVar6 != 0x36) goto LAB_0004ab8c;
        goto LAB_0004ab16;
      }
    }
    iVar6 = (int)**(char **)(iVar8 + DAT_0004ab9c);
    if (8 < iVar6) goto LAB_0004ab8c;
    if ((int)*(char *)(*(int *)(iVar8 + DAT_0004aba0) + iVar6 * 3) ==
        (int)**(short **)(iVar8 + DAT_0004aba4)) {
      iVar6 = DAT_0004abb0 + 0x4ab70;
      local_c = 1;
LAB_0004ab72:
      local_10 = 0xffffffff;
      setPopupInfo(0,0xffffffff,iVar6,DAT_0004abb4);
      **(undefined1 **)(iVar8 + DAT_0004abb8) = 0;
    }
    else if (*(char *)(*(int *)(iVar8 + DAT_0004aba8) + iVar6) != '\0') {
      iVar6 = DAT_0004abac + 0x4ab62;
      local_c = 4;
      goto LAB_0004ab72;
    }
    uVar3 = 0x1b;
  }
  play(uVar3,0);
LAB_0004ab8c:
  return CONCAT44(local_c,local_10);
}

