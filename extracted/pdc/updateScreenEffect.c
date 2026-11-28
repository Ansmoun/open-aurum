// updateScreenEffect @ 00077930

void updateScreenEffect(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  **(undefined4 **)(DAT_0007799c + 0x7793a) = 0;
  **(undefined4 **)(DAT_000779a0 + 0x77942) = 0;
  piVar3 = *(int **)(DAT_000779a4 + 0x7794a);
  iVar1 = *piVar3;
  if (iVar1 < 0) {
    return;
  }
  iVar4 = piVar3[4];
  piVar3[4] = iVar4 + 1;
  if (iVar1 == 1) {
    iVar1 = piVar3[3];
    iVar2 = 0xff;
    if ((iVar1 < 0xce) && (iVar2 = 0, -0x33 < iVar1)) {
      iVar2 = iVar1 + 0x32;
    }
  }
  else {
    if (iVar1 != 2) goto LAB_0007798c;
    iVar1 = piVar3[3];
    iVar2 = 0xff;
    if ((iVar1 <= DAT_000779a8) && (iVar2 = 0, 0x31 < iVar1)) {
      iVar2 = iVar1 + -0x32;
    }
  }
  piVar3[3] = iVar2;
LAB_0007798c:
  if (piVar3[5] <= iVar4 + 1) {
    *piVar3 = -1;
  }
  return;
}

