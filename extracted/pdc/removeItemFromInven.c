// removeItemFromInven @ 0007301c

undefined8 removeItemFromInven(int param_1,short param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  iVar3 = DAT_000730b4 + 0x73028;
  if (-1 < param_1) {
    iVar1 = getItemInvenType();
    if (iVar1 == 1) {
      cVar2 = **(char **)(iVar3 + DAT_000730c0);
      iVar1 = DAT_000730c4;
    }
    else if (iVar1 == 2) {
      cVar2 = **(char **)(iVar3 + DAT_000730c8);
      iVar1 = DAT_000730cc;
    }
    else {
      if (iVar1 != 0) goto LAB_000730ae;
      cVar2 = **(char **)(iVar3 + DAT_000730b8);
      iVar1 = DAT_000730bc;
    }
    iVar4 = *(int *)(iVar3 + iVar1);
    iVar1 = searchItemIdx(iVar4,(int)cVar2,param_1);
    uVar5 = 0;
    if (-1 < iVar1) {
      if (*(char *)(*(int *)(iVar3 + DAT_000730d0) + param_1 * 9 + 5) == '\0') {
        iVar4 = iVar4 + iVar1 * 0x6a;
        uVar5 = 1;
        param_2 = *(short *)(iVar4 + 2) - param_2;
        *(short *)(iVar4 + 2) = param_2;
        if (param_2 < 1) {
          *(undefined2 *)(iVar4 + 2) = 0;
          removeCopyItem(param_1,iVar1);
        }
      }
      else {
        removeCopyItem(param_1,iVar1);
        uVar5 = 1;
      }
    }
  }
LAB_000730ae:
  return CONCAT44(param_1,uVar5);
}

