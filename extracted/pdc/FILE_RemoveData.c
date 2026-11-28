// FILE_RemoveData @ 0007c228

bool FILE_RemoveData(void)

{
  int iVar1;
  
  iVar1 = JNI_RemoveData();
  return iVar1 != 0;
}

