// checkGetGiftItemInven @ 0002f620

int checkGetGiftItemInven(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = getGetGiftListStruct();
  iVar3 = getSelectIndex();
  cVar1 = '\x03';
  if (-1 < iVar3) {
    uVar4 = *(undefined4 *)((iVar3 + 0x10) * 4 + iVar2);
    iVar2 = iVar2 + (iVar3 + 0x14) * 4;
    iVar3 = *(int *)(iVar2 + 4);
    if (iVar3 < 1) {
      iVar3 = 1;
      *(undefined4 *)(iVar2 + 4) = 1;
    }
    cVar1 = checkFullInven((int)(short)uVar4,(int)(short)iVar3);
  }
  return (int)cVar1;
}

