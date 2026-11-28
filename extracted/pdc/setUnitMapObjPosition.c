// setUnitMapObjPosition @ 000335d0

undefined4
setUnitMapObjPosition(int param_1,int param_2,int param_3,undefined1 param_4,char param_5)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (((param_2 < *(char *)(param_1 + DAT_00033618)) &&
      (param_3 < *(char *)(param_1 + DAT_0003361c))) &&
     ((param_5 != '\0' || (*(char *)(param_1 + param_2 * 0x33 + param_3 + DAT_00033620 + 4) == -1)))
     ) {
    uVar1 = 1;
    *(undefined1 *)(param_1 + param_2 * 0x33 + param_3 + DAT_00033620 + 4) = param_4;
  }
  return uVar1;
}

