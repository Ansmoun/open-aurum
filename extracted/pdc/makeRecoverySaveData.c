// makeRecoverySaveData @ 0002d42c

void makeRecoverySaveData(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 local_68 [4];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_28;
  
  iVar1 = getNetworkStruct();
  memset(local_68,0,0x50);
  local_68[1] = 0x30;
  local_68[0] = DAT_0002d4b0;
  local_58 = DAT_0002d4b0;
  local_48 = DAT_0002d4b0;
  local_44 = 0x32;
  local_54 = 0x31;
  local_38 = DAT_0002d4b4;
  iVar5 = 5;
  local_34 = DAT_0002d4b8;
  local_30 = 0x61;
  iVar3 = iVar1 + DAT_0002d4bc;
  iVar4 = 0;
  local_28 = DAT_0002d4c0;
  do {
    iVar2 = UTIL_ByteToInt(iVar3,iVar4);
    if (iVar2 < 1) {
      iVar4 = iVar4 + 4;
    }
    else {
      FILE_SaveNSData(local_68 + *(char *)(iVar1 + iVar4 + DAT_0002d4bc + 4) * 4,
                      iVar1 + iVar4 + DAT_0002d4c4,iVar2);
      iVar4 = iVar4 + 5 + iVar2;
    }
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return;
}

