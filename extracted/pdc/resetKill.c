// resetKill @ 0006aeb4

void resetKill(void)

{
  int iVar1;
  
  iVar1 = DAT_0006aefc + 0x6aebc;
  **(undefined4 **)(iVar1 + DAT_0006af00) = 0;
  **(undefined2 **)(iVar1 + DAT_0006af04) = 0;
  **(undefined1 **)(iVar1 + DAT_0006af08) = 0;
  **(undefined1 **)(iVar1 + DAT_0006af0c) = 0;
  **(undefined1 **)(iVar1 + DAT_0006af10) = 0;
  **(undefined2 **)(iVar1 + DAT_0006af14) = 0;
  **(undefined1 **)(iVar1 + DAT_0006af18) = 0;
  **(undefined2 **)(iVar1 + DAT_0006af1c) = 0;
  **(undefined1 **)(iVar1 + DAT_0006af20) = 0;
  **(undefined1 **)(iVar1 + DAT_0006af24) = 0;
  return;
}

