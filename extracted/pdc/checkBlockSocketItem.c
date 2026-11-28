// checkBlockSocketItem @ 000742d0

bool checkBlockSocketItem(short *param_1)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  if (param_1 != (short *)0x0) {
    iVar2 = checkEquipItem((int)*(char *)(*param_1 * 9 + *(int *)(DAT_00074318 + 0x742e2)));
    bVar1 = false;
    if (iVar2 != 0) {
      bVar1 = (int)(char)param_1[2] <
              (int)*(short *)(*(int *)(DAT_0007431c + 0x742fe) + *param_1 * 0x1a + 0x18);
    }
  }
  return bVar1;
}

