// settingDisplayTxt @ 00058ff8

undefined8 settingDisplayTxt(char *param_1,undefined4 param_2)

{
  char *__dest;
  undefined4 *puVar1;
  undefined4 *puVar2;
  char *__src;
  int iVar3;
  char *__src_00;
  
  __dest = *(char **)(DAT_0005907c + 0x59006);
  puVar1 = *(undefined4 **)(DAT_00059080 + 0x5900c);
  puVar2 = *(undefined4 **)(DAT_00059084 + 0x59010);
  iVar3 = 0;
  if (*__dest != '\0') {
    __src = __dest + 0x32;
    if (*__src == '\0') {
      iVar3 = 1;
    }
    else {
      __src_00 = __dest + 100;
      if (*__src_00 != '\0') {
        strcpy(__dest,__src);
        *puVar1 = puVar1[1];
        *puVar2 = puVar2[1];
        strcpy(__src,__src_00);
        puVar1[1] = puVar1[2];
        puVar2[1] = puVar2[2];
        strcpy(__src_00,param_1);
        puVar1[2] = param_2;
        puVar2[2] = 0;
        goto LAB_00059078;
      }
      iVar3 = 2;
    }
  }
  strcpy(__dest + iVar3 * 0x32,param_1);
  puVar1[iVar3] = param_2;
  puVar2[iVar3] = 0;
LAB_00059078:
  return CONCAT44(param_2,param_1);
}

