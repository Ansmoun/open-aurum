// byteToShort @ 0007bdde

int byteToShort(int param_1,int *param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  
  iVar3 = *param_2;
  uVar2 = *(undefined1 *)(param_1 + iVar3 + 1);
  uVar1 = *(undefined1 *)(param_1 + iVar3);
  *param_2 = iVar3 + 2;
  return (int)CONCAT11(uVar2,uVar1);
}

