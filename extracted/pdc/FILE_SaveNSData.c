// FILE_SaveNSData @ 0007c214

bool FILE_SaveNSData(void)

{
  int iVar1;
  
  iVar1 = JNI_SaveData();
  return iVar1 != 0;
}

