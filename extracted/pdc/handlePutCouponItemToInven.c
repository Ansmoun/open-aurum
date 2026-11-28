// handlePutCouponItemToInven @ 0002fa28

undefined8 handlePutCouponItemToInven(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *__format;
  char *__s;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar1 = getSelectIndex();
  iVar2 = getCashItemListTempStruct();
  uVar4 = *(undefined4 *)(iVar1 * 4 + iVar2);
  iVar2 = getCashItemListTempStruct();
  uVar5 = *(undefined4 *)((iVar1 + 0x1e) * 4 + iVar2);
  iVar2 = getCashItemListTempStruct();
  iVar2 = *(int *)((iVar1 + 0x3c) * 4 + iVar2);
  iVar1 = getItemTotalCount(*(undefined4 *)(DAT_0002fae0 + 0x2fa5c),
                            (int)**(char **)(DAT_0002fadc + 0x2fa54),DAT_0002fae4,
                            *(char **)(DAT_0002fadc + 0x2fa54),param_1,param_2);
  if (iVar1 < 1) {
    __s = (char *)(DAT_0002fae8 + 0x2fa72);
  }
  else if (iVar1 < iVar2) {
    iVar3 = __divsi3(iVar1 * 100,iVar2);
    __s = *(char **)(DAT_0002faec + 0x2fa8c);
    if (iVar3 < 0x32) {
      __format = (char *)(DAT_0002faf0 + 0x2fa96);
    }
    else {
      __format = (char *)(DAT_0002faf4 + 0x2fa9c);
    }
    sprintf(__s,__format,iVar2 - iVar1);
  }
  else {
    iVar1 = checkFullInven((int)(short)uVar4,(int)(short)uVar5);
    uVar4 = 1;
    if (iVar1 == 2) goto LAB_0002fad8;
    __s = (char *)(DAT_0002faf8 + 0x2face);
  }
  param_1 = 0xffffffff;
  setPopupInfo(0,0xffffffff,__s,DAT_0002fafc,0xffffffff,1);
  uVar4 = 0;
LAB_0002fad8:
  return CONCAT44(param_1,uVar4);
}

