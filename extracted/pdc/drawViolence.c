// drawViolence @ 0003a7f0

undefined8 drawViolence(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_0003a854;
  GRP_SetColor(DAT_0003a850);
  iVar1 = iVar1 + 0x3a800;
  uVar3 = 0;
  GRP_FillBox(0,0,**(undefined4 **)(iVar1 + DAT_0003a858),**(undefined4 **)(iVar1 + DAT_0003a85c),0,
              0,param_3);
  GRP_SetAlpha((int)**(short **)(iVar1 + DAT_0003a860));
  uVar2 = 0;
  GRP_DrawImage(**(undefined4 **)(iVar1 + DAT_0003a864),**(undefined4 **)(iVar1 + DAT_0003a868),
                **(int **)(iVar1 + DAT_0003a86c) + -0x14,4);
  iVar1 = handleLogo(DAT_0003a870);
  if (iVar1 != 0) {
    setGameStatusGameMenu(4);
  }
  return CONCAT44(uVar3,uVar2);
}

