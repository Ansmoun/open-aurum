// loadTempGemFile @ 0005d5d8

int loadTempGemFile(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  void *__s;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar6 = DAT_0005d658 + 0x5d5e2;
  iVar1 = MC_fsIsExist(iVar6,1,param_3,param_4,param_4);
  if (iVar1 == 0) {
    __s = malloc(0x400);
    puVar3 = (undefined4 *)(DAT_0005d660 + 0x5d600);
    puVar5 = (undefined4 *)(DAT_0005d65c + 0x5d602);
    memset(__s,0,0x400);
    puVar3 = (undefined4 *)*puVar3;
    puVar5 = (undefined4 *)*puVar5;
    *puVar5 = 8;
    *puVar3 = __s;
    FILE_LoadNSData(iVar6,__s);
    uVar4 = *puVar3;
    uVar2 = FILE_GetNSDataSize(iVar6);
    iVar1 = decapData(uVar4,uVar2);
    if (iVar1 == 0) {
      setGamePlayStatus(1);
      setGameStatusGameMenu(0x18);
      iVar1 = 0;
    }
    else {
      *puVar5 = 0xf0;
      iVar1 = readDataInt();
      iVar1 = (iVar1 >> 1) + DAT_0005d664;
    }
    MC_knlFree(__s);
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

