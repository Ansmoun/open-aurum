// fakeSaveGemData @ 00059cec

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* fakeSaveGemData() */

void fakeSaveGemData(void)

{
  int iVar1;
  void *pvVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  pvVar2 = malloc(1000);
  puVar4 = *(undefined4 **)(DAT_00059d2c + 0x59d00);
  puVar3 = *(undefined4 **)(DAT_00059d30 + 0x59d04);
  *puVar4 = 4;
  iVar1 = DAT_00059d34;
  *puVar3 = pvVar2;
  writeDataInt(**(undefined4 **)(iVar1 + 0x59d10));
  FILE_SaveNSData(DAT_00059d38 + 0x59d20,*puVar3,*puVar4);
  MC_knlFree(pvVar2);
  return;
}

