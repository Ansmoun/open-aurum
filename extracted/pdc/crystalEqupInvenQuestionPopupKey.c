// crystalEqupInvenQuestionPopupKey @ 0003ae4c

undefined8 crystalEqupInvenQuestionPopupKey(char *param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  int *piVar5;
  byte *pbVar6;
  int iVar7;
  char *pcVar8;
  char *local_20;
  int local_1c;
  
  iVar7 = DAT_0003af4c + 0x3ae56;
  local_20 = param_1;
  local_1c = param_2;
  if (**(char **)(iVar7 + DAT_0003af50) == '\0') goto LAB_0003af4a;
  iVar4 = **(int **)(iVar7 + DAT_0003af54);
  if (iVar4 < -2) {
    if (-5 < iVar4) goto LAB_0003ae8c;
    if (iVar4 == -0x10) {
LAB_0003af44:
      setPopupType(0);
      goto LAB_0003af4a;
    }
    if (iVar4 != -5) goto LAB_0003af4a;
LAB_0003ae98:
    if (**(char **)(iVar7 + DAT_0003af58) == '\0') {
      freeTmpItemInven();
      **(undefined1 **)(iVar7 + DAT_0003af5c) = 0;
      iVar4 = DAT_0003af64;
      local_20 = *(char **)(iVar7 + DAT_0003af60);
      *local_20 = '\0';
      pcVar8 = *(char **)(iVar7 + iVar4);
      *pcVar8 = 'p';
      pvVar1 = malloc(0x70);
      **(undefined4 **)(iVar7 + DAT_0003af68) = pvVar1;
      piVar5 = *(int **)(iVar7 + DAT_0003af6c);
      *piVar5 = (int)pvVar1;
      for (iVar4 = 0; (char)iVar4 < *pcVar8; iVar4 = iVar4 + 1) {
        *(undefined1 *)(*piVar5 + iVar4) = 0xff;
      }
      iVar4 = 0;
      local_1c = *(int *)(iVar7 + DAT_0003af70);
      do {
        iVar2 = checkEmptySocketItem(iVar4 * 0x6a + local_1c);
        if (iVar2 != 0) {
          *(char *)(*piVar5 + (int)*local_20) = (char)iVar4;
          *local_20 = *local_20 + '\x01';
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 != 8);
      setPopupType(0x11);
      bVar3 = 1;
      pbVar6 = *(byte **)(iVar7 + DAT_0003af74);
    }
    else {
      if (**(char **)(iVar7 + DAT_0003af58) != '\x01') goto LAB_0003af4a;
      getItemList(0xb);
      setPopupType(0x11);
      bVar3 = 2;
      pbVar6 = *(byte **)(iVar7 + DAT_0003af74);
    }
  }
  else {
    if (iVar4 != 0x34) {
      if (iVar4 < 0x35) {
        if (iVar4 != 0x30) goto LAB_0003af4a;
        goto LAB_0003af44;
      }
      if (iVar4 == 0x35) goto LAB_0003ae98;
      if (iVar4 != 0x36) goto LAB_0003af4a;
    }
LAB_0003ae8c:
    pbVar6 = *(byte **)(iVar7 + DAT_0003af58);
    bVar3 = *pbVar6 ^ 1;
  }
  *pbVar6 = bVar3;
LAB_0003af4a:
  return CONCAT44(local_1c,local_20);
}

