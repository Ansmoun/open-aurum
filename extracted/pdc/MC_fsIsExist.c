// MC_fsIsExist @ 0007c00e

int MC_fsIsExist(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FILE_FileExist();
  if (iVar1 == 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = (param_2 == 1) - 1;
  }
  return iVar1;
}

