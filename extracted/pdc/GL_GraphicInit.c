// GL_GraphicInit @ 0007c820

void GL_GraphicInit(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_0007c878 + 0x7c82c;
  **(undefined4 **)(iVar2 + DAT_0007c87c) = 0;
  iVar1 = DAT_0007c884;
  **(undefined4 **)(iVar2 + DAT_0007c880) = 0;
  **(undefined4 **)(iVar2 + DAT_0007c888) = 0;
  **(undefined4 **)(iVar2 + DAT_0007c88c) = 0x3f800000;
  **(undefined4 **)(iVar2 + DAT_0007c890) = 0;
  **(undefined4 **)(iVar2 + DAT_0007c894) = 0;
  **(undefined4 **)(iVar2 + DAT_0007c898) = 0;
  GL_Init(**(undefined4 **)(iVar2 + DAT_0007c89c),**(undefined4 **)(iVar2 + DAT_0007c8a0),
          **(undefined4 **)(iVar2 + DAT_0007c8a4),**(undefined4 **)(iVar2 + iVar1));
  return;
}

