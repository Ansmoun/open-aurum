// drawKeyInfo @ 0004d2bc

void drawKeyInfo(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = isThisTouchPhone();
  if (iVar1 == 0) {
    iVar1 = 0;
    if (param_1 - 0x23U < 0x17) {
      iVar1 = (int)*(char *)(DAT_0004d304 + 0x4d317 + (param_1 - 0x23U));
    }
    GRP_DrawSubImage(param_2,param_3,0xb,0xb,
                     *(undefined4 *)(*(int *)(DAT_0004d308 + 0x4d2e6) + 0x50),iVar1 * 0xb,0,0,0);
  }
  return;
}

