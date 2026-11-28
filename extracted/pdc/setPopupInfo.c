// setPopupInfo @ 0003b334

undefined8
setPopupInfo(char *param_1,undefined4 param_2,char *param_3,undefined4 param_4,short param_5,
            undefined4 param_6)

{
  size_t sVar1;
  undefined4 *puVar2;
  short sStack_1a;
  
  puVar2 = *(undefined4 **)(DAT_0003b398 + 0x3b340);
  *puVar2 = param_2;
  sStack_1a = param_5 >> 0xf;
  if (param_1 != (char *)0x0) {
    sVar1 = strlen(param_1);
    if (0x80 < sVar1) goto LAB_0003b394;
    strcpy((char *)(puVar2 + 1),param_1);
  }
  puVar2[0x21] = param_4;
  if (param_3 != (char *)0x0) {
    sVar1 = strlen(param_3);
    if (0x200 < sVar1) goto LAB_0003b394;
    strcpy((char *)(puVar2 + 0x22),param_3);
  }
  *(short *)(puVar2 + 0xa2) = param_5;
  setPopupType(param_6);
LAB_0003b394:
  return CONCAT26(sStack_1a,CONCAT24(param_5,param_1));
}

