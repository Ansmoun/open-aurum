// clearDialogVariable @ 0005a008

void clearDialogVariable(void)

{
  int iVar1;
  
  iVar1 = DAT_0005a064 + 0x5a012;
  **(undefined4 **)(iVar1 + DAT_0005a068) = 0xffffffff;
  **(undefined4 **)(iVar1 + DAT_0005a06c) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a070) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a074) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a078) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a07c) = 0;
  **(undefined1 **)(iVar1 + DAT_0005a080) = 0;
  **(undefined1 **)(iVar1 + DAT_0005a084) = 0;
  **(undefined1 **)(iVar1 + DAT_0005a088) = 0;
  **(undefined1 **)(iVar1 + DAT_0005a08c) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a090) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a094) = 0;
  **(undefined4 **)(iVar1 + DAT_0005a098) = 0;
  return;
}

