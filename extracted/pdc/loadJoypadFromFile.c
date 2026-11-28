// loadJoypadFromFile @ 00059e30

undefined8 loadJoypadFromFile(void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 *__dest;
  int iVar6;
  int *piVar7;
  void *local_20;
  
  iVar5 = DAT_00059f44;
  iVar6 = DAT_00059f40 + 0x59e3c;
  iVar1 = MC_fsIsExist(iVar6,1);
  iVar5 = iVar5 + 0x59e46;
  __dest = *(undefined4 **)(iVar5 + DAT_00059f48);
  if (iVar1 == 0) {
    local_20 = malloc(1000);
    piVar4 = *(int **)(iVar5 + DAT_00059f50);
    *piVar4 = (int)local_20;
    piVar7 = *(int **)(iVar5 + DAT_00059f54);
    *piVar7 = 4;
    FILE_LoadNSData(iVar6,local_20);
    uVar3 = readDataInt();
    puVar2 = *(undefined4 **)(iVar5 + DAT_00059f58);
    *puVar2 = uVar3;
    uVar3 = readDataInt();
    puVar2[1] = uVar3;
    uVar3 = readDataInt();
    puVar2[2] = uVar3;
    uVar3 = readDataInt();
    puVar2[3] = uVar3;
    uVar3 = readDataInt();
    puVar2[4] = uVar3;
    uVar3 = readDataInt();
    puVar2[5] = uVar3;
    uVar3 = readDataInt();
    puVar2[6] = uVar3;
    uVar3 = readDataInt();
    puVar2[7] = uVar3;
    uVar3 = readDataInt();
    puVar2[8] = uVar3;
    uVar3 = readDataInt();
    puVar2[9] = uVar3;
    uVar3 = readDataInt();
    puVar2[10] = uVar3;
    uVar3 = readDataInt();
    puVar2[0xb] = uVar3;
    uVar3 = readDataInt();
    puVar2[0xc] = uVar3;
    uVar3 = readDataInt();
    puVar2[0xd] = uVar3;
    uVar3 = readDataInt();
    puVar2[0xe] = uVar3;
    uVar3 = readDataInt();
    puVar2[0xf] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x10] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x11] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x12] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x13] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x14] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x15] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x16] = uVar3;
    uVar3 = readDataInt();
    puVar2[0x17] = uVar3;
    iVar5 = *piVar7;
    memcpy(__dest,(void *)(*piVar4 + iVar5),0x10);
    *piVar7 = iVar5 + 0x10;
    MC_knlFree(local_20);
  }
  else {
    getCurrentTime();
    puVar2 = *(undefined4 **)(iVar5 + DAT_00059f4c);
    *__dest = *puVar2;
    uVar3 = puVar2[2];
    __dest[1] = puVar2[1];
    __dest[2] = uVar3;
    __dest[3] = 1;
    saveJoypad2File();
    local_20 = param_1;
  }
  return CONCAT44(local_20,(uint)(iVar1 == 0));
}

