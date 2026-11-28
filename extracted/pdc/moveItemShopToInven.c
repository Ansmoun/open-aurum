// moveItemShopToInven @ 000754dc

undefined4 moveItemShopToInven(int param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  void *__dest;
  char *pcVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  char local_28;
  char local_24;
  
  iVar8 = DAT_0007560c + 0x754e8;
  pcVar5 = *(char **)(iVar8 + DAT_00075610);
  cVar1 = *pcVar5;
  piVar9 = *(int **)(iVar8 + DAT_00075614);
  if (cVar1 == '\x03') {
    iVar3 = DAT_00075618;
LAB_0007550e:
    *piVar9 = param_1 * 0x6a + *(int *)(iVar8 + iVar3);
  }
  else if (cVar1 == '\x04') {
    iVar3 = DAT_0007561c;
    goto LAB_0007550e;
  }
  iVar6 = (int)*(short *)*piVar9;
  sVar2 = ((short *)*piVar9)[1];
  iVar3 = getItemInvenType(iVar6);
  if (iVar3 == 1) {
    local_28 = **(char **)(iVar8 + DAT_0007562c);
    local_24 = **(char **)(iVar8 + DAT_00075630);
    iVar4 = DAT_00075634;
  }
  else if (iVar3 == 2) {
    local_28 = **(char **)(iVar8 + DAT_00075638);
    local_24 = **(char **)(iVar8 + DAT_0007563c);
    iVar4 = DAT_00075640;
  }
  else {
    if (iVar3 != 0) {
      return 0;
    }
    local_28 = **(char **)(iVar8 + DAT_00075620);
    local_24 = **(char **)(iVar8 + DAT_00075624);
    iVar4 = DAT_00075628;
  }
  iVar7 = *(int *)(iVar8 + iVar4);
  iVar4 = checkFullInven(iVar6,(int)sVar2);
  if (iVar4 != 2) {
    return 0;
  }
  iVar4 = searchEmptyIdx(iVar7,(int)local_28);
  if (iVar4 < 0) {
    return 0;
  }
  __dest = (void *)(iVar7 + iVar4 * 0x6a);
  setItem(__dest,iVar6,(int)*(char *)(*piVar9 + 0x12));
  cVar1 = *pcVar5;
  if (cVar1 == '\x03') {
    iVar6 = DAT_00075618;
  }
  else {
    if (cVar1 != '\x04') goto LAB_000755d4;
    iVar6 = DAT_0007561c;
  }
  memcpy(__dest,(void *)(param_1 * 0x6a + *(int *)(iVar8 + iVar6)),0x6a);
LAB_000755d4:
  if (iVar3 == 1) {
    **(char **)(iVar8 + DAT_00075630) = local_24 + '\x01';
    return 1;
  }
  if (iVar3 == 2) {
    iVar3 = DAT_0007563c;
  }
  else {
    if (iVar3 != 0) {
      return 1;
    }
    iVar3 = DAT_00075624;
  }
  **(char **)(iVar8 + iVar3) = local_24 + '\x01';
  return 1;
}

