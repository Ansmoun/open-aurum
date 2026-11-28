// drawMainMenuBG @ 000392b4

undefined8 drawMainMenuBG(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  iVar1 = DAT_00039320;
  GRP_SetColor(0);
  iVar1 = iVar1 + 0x392c4;
  GRP_FillBox(0,0,**(undefined4 **)(iVar1 + DAT_00039324),**(undefined4 **)(iVar1 + DAT_00039328),0,
              0,param_3);
  GRP_SetScale(3);
  puVar3 = *(undefined4 **)(iVar1 + DAT_0003932c);
  piVar4 = *(int **)(iVar1 + DAT_00039330);
  piVar2 = *(int **)(iVar1 + DAT_00039334);
  GRP_DrawImageEX(*puVar3,*piVar4,*piVar2,4,0,0);
  GRP_SetScale(3);
  uVar5 = 0;
  uVar6 = 0;
  GRP_DrawImageEX(puVar3[1],*piVar4 + 0x31,*piVar2 + -2,4);
  GRP_SetScale(0);
  return CONCAT44(uVar6,uVar5);
}

