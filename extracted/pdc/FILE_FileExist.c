// FILE_FileExist @ 0007c234

uint FILE_FileExist(void)

{
  uint uVar1;
  
  uVar1 = JNI_GetDataSize();
  return ~uVar1 >> 0x1f;
}

