// drawCancelButton @ 00070bdc

undefined8 drawCancelButton(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = isThisTouchPhone();
  if (iVar1 != 0) {
    param_1 = 0;
    GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_00070c08 + 0x70bee) + 0x6c),
                  **(int **)(DAT_00070c0c + 0x70bf6) + -0x14,0x14,4,0,param_2,param_3);
  }
  return CONCAT44(param_2,param_1);
}

