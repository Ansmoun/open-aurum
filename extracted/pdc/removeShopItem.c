// removeShopItem @ 00072840

undefined8 removeShopItem(uint param_1,int param_2)

{
  void *pvVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint local_20;
  int local_1c;
  
  iVar4 = DAT_00072918 + 0x7284c;
  if (**(char **)(iVar4 + DAT_0007291c) == '\x03') {
    iVar6 = 0;
    local_20 = 0;
    uVar5 = param_1;
    while( true ) {
      pcVar3 = *(char **)(iVar4 + DAT_00072924);
      cVar2 = *pcVar3;
      if ((int)cVar2 <= (int)(char)uVar5) break;
      if ((int)(local_20 + param_1) < cVar2 + -1) {
        pvVar1 = (void *)(*(int *)(iVar4 + DAT_00072920) + param_1 * 0x6a + iVar6);
        memcpy(pvVar1,(void *)((int)pvVar1 + 0x6a),0x6a);
      }
      else {
        *(undefined2 *)(*(int *)(iVar4 + DAT_00072920) + param_1 * 0x6a + iVar6) = 0xffff;
      }
      local_20 = local_20 + 1;
      uVar5 = uVar5 + 1 & 0xff;
      iVar6 = iVar6 + 0x6a;
    }
  }
  else {
    local_20 = param_1;
    local_1c = param_2;
    if (**(char **)(iVar4 + DAT_0007291c) != '\x04') goto LAB_00072916;
    iVar6 = 0;
    local_20 = 0;
    uVar5 = param_1;
    while( true ) {
      pcVar3 = *(char **)(iVar4 + DAT_0007292c);
      cVar2 = *pcVar3;
      if ((int)cVar2 <= (int)(char)uVar5) break;
      if ((int)(local_20 + param_1) < cVar2 + -1) {
        pvVar1 = (void *)(*(int *)(iVar4 + DAT_00072928) + param_1 * 0x6a + iVar6);
        memcpy(pvVar1,(void *)((int)pvVar1 + 0x6a),0x6a);
      }
      else {
        *(undefined2 *)(*(int *)(iVar4 + DAT_00072928) + param_1 * 0x6a + iVar6) = 0xffff;
      }
      local_20 = local_20 + 1;
      uVar5 = uVar5 + 1 & 0xff;
      iVar6 = iVar6 + 0x6a;
    }
  }
  local_1c = param_1 * 0x6a;
  *pcVar3 = cVar2 + -1;
LAB_00072916:
  return CONCAT44(local_1c,local_20);
}

