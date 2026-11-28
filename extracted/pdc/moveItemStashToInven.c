// moveItemStashToInven @ 0007537c

bool moveItemStashToInven(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  short *__src;
  int *piVar4;
  int iVar5;
  int iVar6;
  void *__dest;
  int iVar7;
  char local_24;
  char local_20;
  
  iVar6 = DAT_000754a8 + 0x75388;
  __src = (short *)(param_1 * 0x6a + *(int *)(iVar6 + DAT_000754ac));
  piVar4 = *(int **)(iVar6 + DAT_000754b0);
  *piVar4 = (int)__src;
  sVar1 = __src[1];
  if (param_1 < 0) {
    return false;
  }
  iVar7 = (int)*__src;
  if (iVar7 < 0) {
    return true;
  }
  iVar2 = getItemInvenType(iVar7);
  if (iVar2 == 1) {
    local_24 = **(char **)(iVar6 + DAT_000754c0);
    local_20 = **(char **)(iVar6 + DAT_000754c4);
    iVar3 = DAT_000754c8;
  }
  else if (iVar2 == 2) {
    local_24 = **(char **)(iVar6 + DAT_000754cc);
    local_20 = **(char **)(iVar6 + DAT_000754d0);
    iVar3 = DAT_000754d4;
  }
  else {
    if (iVar2 != 0) {
      return false;
    }
    local_24 = **(char **)(iVar6 + DAT_000754b4);
    local_20 = **(char **)(iVar6 + DAT_000754b8);
    iVar3 = DAT_000754bc;
  }
  iVar5 = *(int *)(iVar6 + iVar3);
  iVar3 = checkFullInven(iVar7,(int)sVar1);
  if (iVar3 != 2) {
    return false;
  }
  if (*(char *)(*(int *)(iVar6 + DAT_000754d8) + iVar7 * 9 + 5) == '\0') {
    iVar6 = putItemToInven(iVar7,(int)sVar1,0);
    return iVar6 == 0;
  }
  iVar3 = searchEmptyIdx(iVar5,(int)local_24);
  if (iVar3 < 0) {
    return false;
  }
  __dest = (void *)(iVar5 + iVar3 * 0x6a);
  setItem(__dest,iVar7,(int)*(char *)(*piVar4 + 0x12));
  memcpy(__dest,__src,0x6a);
  if (iVar2 == 1) {
    **(char **)(iVar6 + DAT_000754c4) = local_20 + '\x01';
    return true;
  }
  if (iVar2 == 2) {
    iVar7 = DAT_000754d0;
  }
  else {
    if (iVar2 != 0) {
      return true;
    }
    iVar7 = DAT_000754b8;
  }
  **(char **)(iVar6 + iVar7) = local_20 + '\x01';
  return true;
}

