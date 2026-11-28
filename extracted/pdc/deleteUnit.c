// deleteUnit @ 0005911c

void deleteUnit(int param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  char cVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  
  iVar7 = *(int *)(DAT_000591d8 + 0x59128);
  uVar2 = 0;
  do {
    uVar11 = uVar2;
    cVar6 = (char)uVar11;
    if ((int)*(char *)(iVar7 + param_1) <= (int)cVar6) {
      return;
    }
    iVar9 = *(int *)(DAT_000591dc + 0x59144);
    pcVar8 = *(char **)(param_1 * 0xa0 + iVar9 + uVar11 * 4);
    uVar2 = uVar11 + 1;
  } while (*pcVar8 != param_2);
  uVar3 = cPtO((int)*(short *)(pcVar8 + 0x92));
  iVar10 = (param_1 * 0x28 + uVar11) * 4;
  uVar4 = cPtO((int)*(short *)(*(int *)(iVar10 + iVar9) + 0x94));
  removeUnitPosition(*(undefined4 *)(DAT_000591e0 + 0x59186),uVar3,uVar4,
                     (int)**(char **)(iVar10 + iVar9));
  returnUnitToPool(*(undefined4 *)(iVar10 + iVar9));
  iVar10 = 0;
  bVar1 = *(byte *)(iVar7 + param_1);
  while( true ) {
    iVar10 = iVar10 + 4;
    if ((int)((uint)bVar1 * 0x1000000) <= (int)(uVar11 * 0x1000000)) break;
    iVar5 = iVar9 + (param_1 * 0x28 + (int)cVar6) * 4;
    uVar11 = (uVar11 & 0xff) + 1;
    *(undefined4 *)(iVar5 + iVar10 + -4) = *(undefined4 *)(iVar5 + iVar10);
  }
  *(byte *)(iVar7 + param_1) = bVar1 - 1;
  return;
}

