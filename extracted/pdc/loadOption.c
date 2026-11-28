// loadOption @ 0005f0d4

void loadOption(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  void *__s;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = DAT_0005f1bc + 0x5f0e0;
  uVar4 = *(undefined4 *)(iVar3 + DAT_0005f1c0);
  iVar2 = MC_fsIsExist(uVar4,1,param_3,DAT_0005f1c0,param_4);
  if (iVar2 == 0) {
    __s = malloc(100);
    memset(__s,0,100);
    **(undefined4 **)(iVar3 + DAT_0005f1c4) = __s;
    **(undefined4 **)(iVar3 + DAT_0005f1c8) = 0;
    FILE_LoadNSData(uVar4,__s);
    uVar4 = readDataInt();
    **(undefined4 **)(iVar3 + DAT_0005f1cc) = uVar4;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1d0) = uVar1;
    soundSetting();
    uVar1 = readDataByte();
    **(undefined1 **)(iVar3 + DAT_0005f1d4) = uVar1;
    iVar2 = readDataByte();
    **(undefined1 **)(iVar3 + DAT_0005f1d8) = (char)iVar2;
    if (0 < iVar2) {
      setGameSpeed();
    }
    uVar1 = readDataByte();
    **(undefined1 **)(iVar3 + DAT_0005f1dc) = uVar1;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1e0) = uVar1;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1e4) = uVar1;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1e8) = uVar1;
    uVar1 = readDataByte();
    **(undefined1 **)(iVar3 + DAT_0005f1ec) = uVar1;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1f0) = uVar1;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1f4) = uVar1;
    readDataBoolean();
    setRegistExperience();
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1f8) = uVar1;
    uVar1 = readDataBoolean();
    **(undefined1 **)(iVar3 + DAT_0005f1fc) = uVar1;
    uVar1 = readDataByte();
    **(undefined1 **)(iVar3 + DAT_0005f200) = uVar1;
    MC_knlFree(__s);
  }
  else {
    saveOption();
  }
  return;
}

