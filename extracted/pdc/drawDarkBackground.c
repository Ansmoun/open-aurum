// drawDarkBackground @ 000501b4

undefined8 drawDarkBackground(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = isPad();
  iVar3 = DAT_0005023c + 0x501c2;
  if (iVar1 == 0) {
    iVar2 = getDeviceType();
    if (iVar2 == 2) {
      GRP_SetAlpha(0x7d);
      GRP_SetColor(0);
      param_2 = iVar1;
      GRP_FillBox(0,0,**(undefined4 **)(iVar3 + DAT_0005024c),
                  **(undefined4 **)(iVar3 + DAT_00050250));
    }
    else {
      iVar1 = 1;
      GRP_DrawImage(*(undefined4 *)(*(int *)(iVar3 + DAT_00050240) + 0xc4),
                    **(undefined4 **)(iVar3 + DAT_00050244),**(undefined4 **)(iVar3 + DAT_00050248),
                    4,1,param_2,param_3);
    }
  }
  else {
    GRP_SetScale(3);
    iVar1 = 0;
    param_2 = 1;
    GRP_DrawImageEX(*(undefined4 *)(*(int *)(iVar3 + DAT_00050240) + 0xc4),
                    **(undefined4 **)(iVar3 + DAT_00050244),**(undefined4 **)(iVar3 + DAT_00050248),
                    4);
  }
  return CONCAT44(param_2,iVar1);
}

