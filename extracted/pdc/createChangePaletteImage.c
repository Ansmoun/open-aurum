// createChangePaletteImage @ 000701d4

undefined4 createChangePaletteImage(undefined4 param_1,undefined4 param_2,int param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_20;
  int local_1c [2];
  
  local_20 = 0;
  local_1c[0] = 0;
  if (param_3 < 0) {
    uVar2 = JNI_CreateImage();
  }
  else {
    uVar2 = FILE_GetResourceData(param_2,&local_20);
    FILE_GetResourceData(param_1,local_1c);
    iVar3 = PNG_Get_PLTE_POS(local_20);
    iVar4 = PNG_Get_PLTE_Count(local_20,iVar3);
    iVar5 = local_1c[0];
    iVar6 = 0;
    while (iVar6 < *(char *)(local_1c[0] + 4)) {
      pcVar1 = (char *)(iVar5 + 5);
      iVar5 = iVar5 + 5;
      if (*pcVar1 == param_3) {
        iVar5 = UTIL_ByteToInt(local_1c[0],iVar6 * 5 + 6);
        goto LAB_00070240;
      }
      iVar6 = iVar6 + 1;
    }
    iVar5 = 0;
LAB_00070240:
    memcpy((void *)(local_20 + iVar3 + 8),(void *)(local_1c[0] + iVar5),iVar4 * 3);
    PNG_Write_CRC(local_20,iVar3);
    uVar2 = JNI_CreateDataImage(local_20,uVar2);
    UTIL_ByteToInt(local_1c[0],0);
    MC_knlFree(local_1c[0]);
    MC_knlFree(local_20);
  }
  return uVar2;
}

