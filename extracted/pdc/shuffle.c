// shuffle @ 0007bd4a

void shuffle(int param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = 0;
  iVar6 = param_2 * 4;
  while( true ) {
    param_2 = param_2 + -1;
    iVar5 = iVar5 + -4;
    if (param_2 < 0) break;
    iVar1 = getRandom(param_2);
    iVar4 = param_1 + iVar6;
    puVar2 = (undefined4 *)(param_1 + iVar1 * 4);
    uVar3 = *(undefined4 *)(iVar4 + iVar5);
    *(undefined4 *)(iVar4 + iVar5) = *puVar2;
    *puVar2 = uVar3;
  }
  return;
}

