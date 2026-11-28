// inGameMenuLostMemoryKey @ 0004d09c

undefined8 inGameMenuLostMemoryKey(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  byte bVar4;
  int iVar5;
  byte *pbVar6;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar3 = DAT_0004d194 + 0x4d0a6;
  local_10 = param_1;
  local_c = param_2;
  if (**(char **)(iVar3 + DAT_0004d198) == '\0') goto LAB_0004d190;
  iVar5 = **(int **)(iVar3 + DAT_0004d19c);
  if (iVar5 == -1) {
LAB_0004d0f4:
    pbVar6 = *(byte **)(iVar3 + DAT_0004d1a0);
    bVar1 = *pbVar6;
    bVar4 = bVar1 - 1;
    if (bVar1 == 0 || (int)((uint)bVar1 * 0x1000000) < 0) goto LAB_0004d190;
  }
  else if (iVar5 < 0) {
    if (iVar5 == -4) {
LAB_0004d128:
      pbVar6 = *(byte **)(iVar3 + DAT_0004d1a0);
      if ('\x17' < (char)*pbVar6) goto LAB_0004d190;
      bVar4 = *pbVar6 + 6;
    }
    else {
      if (iVar5 < -3) {
        if (iVar5 == -0x10) {
LAB_0004d182:
          setGamePlayStatus(2);
          uVar2 = 0x1c;
        }
        else {
          if (iVar5 != -5) goto LAB_0004d190;
LAB_0004d13c:
          iVar5 = (int)**(char **)(iVar3 + DAT_0004d1a0);
          if (*(char *)(*(int *)(iVar3 + DAT_0004d1a4) + iVar5) != '\x01') goto LAB_0004d190;
          local_10 = 0xffffffff;
          local_c = 0x17;
          setPopupInfo(iVar5 * 0x29 + *(int *)(iVar3 + DAT_0004d1a8),DAT_0004d1b0,
                       iVar5 * 0x1b1 + *(int *)(iVar3 + DAT_0004d1ac),DAT_0004d1b0);
          uVar2 = 0x1b;
        }
        play(uVar2,0);
        goto LAB_0004d190;
      }
      if (iVar5 == -3) goto LAB_0004d116;
      if (iVar5 != -2) goto LAB_0004d190;
LAB_0004d104:
      pbVar6 = *(byte **)(iVar3 + DAT_0004d1a0);
      bVar4 = *pbVar6 + 1;
      if ('\x1c' < (char)*pbVar6) goto LAB_0004d190;
    }
  }
  else {
    if (iVar5 != 0x34) {
      if (iVar5 < 0x35) {
        if (iVar5 == 0x30) goto LAB_0004d182;
        if (iVar5 != 0x32) goto LAB_0004d190;
        goto LAB_0004d0f4;
      }
      if (iVar5 != 0x36) {
        if (iVar5 < 0x36) goto LAB_0004d13c;
        if (iVar5 != 0x38) goto LAB_0004d190;
        goto LAB_0004d104;
      }
      goto LAB_0004d128;
    }
LAB_0004d116:
    pbVar6 = *(byte **)(iVar3 + DAT_0004d1a0);
    bVar4 = *pbVar6 - 6;
    if ((char)*pbVar6 < '\x06') goto LAB_0004d190;
  }
  *pbVar6 = bVar4;
LAB_0004d190:
  return CONCAT44(local_c,local_10);
}

