// setPackageItemInfoIphone @ 00076728

void setPackageItemInfoIphone
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = getPackageItemIndex(param_2);
  iVar1 = *(int *)(DAT_00076790 + 0x7673c) + iVar1 * 0x16;
  setPackageItemInfo(param_1,0,(int)*(short *)(iVar1 + 2),(int)*(short *)(iVar1 + 4),param_4);
  setPackageItemInfo(param_1,1,(int)*(short *)(iVar1 + 6),(int)*(short *)(iVar1 + 8));
  setPackageItemInfo(param_1,2,(int)*(short *)(iVar1 + 10),(int)*(short *)(iVar1 + 0xc));
  setPackageItemInfo(param_1,3,(int)*(short *)(iVar1 + 0xe),(int)*(short *)(iVar1 + 0x10));
  setPackageItemInfo(param_1,4,(int)*(short *)(iVar1 + 0x12),(int)*(short *)(iVar1 + 0x14));
  return;
}

