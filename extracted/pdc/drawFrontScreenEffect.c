// drawFrontScreenEffect @ 00077a04

undefined8 drawFrontScreenEffect(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = GRP_Get16bitColor();
  piVar2 = *(int **)(DAT_00077a50 + 0x77a12);
  if ((-1 < *piVar2) && ((char)piVar2[1] != '\0')) {
    GRP_SetColor(piVar2[2]);
    GRP_SetAlpha(piVar2[3]);
    param_1 = 0;
    param_2 = 0;
    GRP_FillBox(0,0,**(undefined4 **)(DAT_00077a54 + 0x77a34),
                **(undefined4 **)(DAT_00077a58 + 0x77a3c),0,0,param_3);
    GRP_Set16bitColor(uVar1);
  }
  return CONCAT44(param_2,param_1);
}

