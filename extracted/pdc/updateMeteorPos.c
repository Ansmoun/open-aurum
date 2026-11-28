// updateMeteorPos @ 00067170

void updateMeteorPos(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  param_2 = *(int *)(param_1 + 0x28) - param_2;
  if (param_2 < 5) {
    if (param_2 == 0) {
      iVar4 = (int)((uint)*(byte *)(param_1 + 0xc) << 0x18) >> 0x17;
      iVar3 = *(int *)(DAT_000671cc + 0x6718a);
      iVar2 = param_3 * *(char *)(iVar4 + iVar3) + *(int *)(param_1 + 0x10);
      *(int *)(param_1 + 0x18) = iVar2;
      cVar1 = *(char *)(iVar3 + iVar4 + 1);
      *(int *)(param_1 + 0x20) = iVar2 + 0xaa;
      iVar2 = cVar1 * param_3 + *(int *)(param_1 + 0x14);
      *(int *)(param_1 + 0x1c) = iVar2;
      *(int *)(param_1 + 0x24) = iVar2 + -0x8c;
    }
    else {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + param_2 * -0x11;
      *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + param_2 * 0xe;
      deleteMovingEffectObject();
    }
  }
  return;
}

