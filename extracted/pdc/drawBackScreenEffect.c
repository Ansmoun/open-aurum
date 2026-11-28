// drawBackScreenEffect @ 000779ac

undefined8 drawBackScreenEffect(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar1 = GRP_Get16bitColor();
  piVar2 = *(int **)(DAT_000779f8 + 0x779ba);
  local_18 = param_1;
  local_14 = param_2;
  if ((-1 < *piVar2) && ((char)piVar2[1] == '\0')) {
    GRP_SetColor(piVar2[2]);
    GRP_SetAlpha(piVar2[3]);
    GRP_FillBox(0,0,**(undefined4 **)(DAT_000779fc + 0x779dc),
                **(undefined4 **)(DAT_00077a00 + 0x779e4));
    GRP_Set16bitColor(uVar1);
    local_18 = 0;
    local_14 = 0;
  }
  return CONCAT44(local_14,local_18);
}

