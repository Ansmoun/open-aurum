// setSendSaveData @ 0002d37c

int setSendSaveData(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_68 [4];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_28;
  
  iVar2 = getNetworkStruct();
  memset(local_68,0,0x50);
  local_68[1] = 0x30;
  local_68[0] = DAT_0002d414;
  local_58 = DAT_0002d414;
  local_48 = DAT_0002d414;
  local_44 = 0x32;
  local_54 = 0x31;
  local_38 = DAT_0002d418;
  iVar6 = 0;
  local_34 = DAT_0002d41c;
  local_30 = 0x61;
  iVar4 = iVar2 + DAT_0002d420;
  iVar5 = 0;
  local_28 = DAT_0002d424;
  do {
    iVar3 = getFileSize(local_68 + iVar6 * 4);
    if (iVar3 < 1) {
      UTIL_IntToByte(0,iVar4,iVar5);
      iVar5 = iVar5 + 4;
    }
    else {
      UTIL_IntToByte(iVar3,iVar4,iVar5);
      iVar1 = DAT_0002d428;
      *(char *)(iVar2 + iVar5 + DAT_0002d420 + 4) = (char)iVar6;
      FILE_LoadNSData(local_68 + iVar6 * 4,iVar2 + iVar5 + iVar1);
      iVar5 = iVar5 + 5 + iVar3;
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 != 5);
  return iVar5;
}

