// MC_knlGetResourceID @ 0007bfd0

undefined4 MC_knlGetResourceID(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FILE_FileExist();
  if (iVar1 == 0) {
    *param_2 = 0;
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = FILE_GetNSDataSize(param_1);
    *param_2 = uVar2;
    uVar2 = 0;
  }
  return uVar2;
}

