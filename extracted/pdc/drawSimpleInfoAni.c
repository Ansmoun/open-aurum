// drawSimpleInfoAni @ 0005bf4c

undefined8 drawSimpleInfoAni(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int local_18;
  
  iVar1 = getSimpleInfo();
  iVar2 = *(int *)(iVar1 + 0x40);
  local_18 = param_1;
  if (0 < iVar2) {
    if (iVar2 < 0x1f) {
      local_18 = 0xcc;
      if ((iVar2 < 4) && (local_18 = iVar2 * 0x32, local_18 < 100)) {
        local_18 = 100;
      }
      piVar3 = *(int **)(DAT_0005bfcc + 0x5bf90);
      drawGameUIMapBox(*piVar3 + -0x7d,0x41 - ((int)*(char *)(iVar2 + DAT_0005bfc8 + 0x5bf9c) >> 1),
                       0xfa);
      if (*(int *)(iVar1 + 0x40) < 0x1c) {
        GRP_SetColor(DAT_0005bfd0);
        iVar2 = local_18;
        if (3 < *(int *)(iVar1 + 0x40)) {
          iVar2 = 0xff;
        }
        GRP_SetAlpha(iVar2);
        GL_DrawString(iVar1,*piVar3,0x41,4);
      }
      *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 0x40) + -1;
    }
    else {
      *(int *)(iVar1 + 0x40) = iVar2 + -1;
    }
  }
  return CONCAT44(param_2,local_18);
}

