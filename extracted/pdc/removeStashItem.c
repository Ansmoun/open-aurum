// removeStashItem @ 000727d8

undefined8 removeStashItem(int param_1)

{
  char cVar1;
  char *pcVar2;
  void *__src;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0;
  iVar5 = DAT_00072834 + 0x727ea;
  iVar7 = 0;
  while( true ) {
    iVar3 = iVar7 + param_1;
    pcVar2 = *(char **)(iVar5 + DAT_0007283c);
    iVar7 = iVar7 + 1;
    iVar6 = iVar6 + 0x6a;
    cVar1 = *pcVar2;
    iVar4 = cVar1 + -1;
    if (iVar4 <= iVar3) break;
    __src = (void *)(param_1 * 0x6a + *(int *)(iVar5 + DAT_00072838) + iVar6);
    memcpy((void *)((int)__src + -0x6a),__src,0x6a);
  }
  if (0 < cVar1) {
    *(undefined2 *)(iVar4 * 0x6a + *(int *)(iVar5 + DAT_00072838)) = 0xffff;
  }
  *pcVar2 = cVar1 + -1;
  return CONCAT44(param_1 * 0x6a,param_1);
}

