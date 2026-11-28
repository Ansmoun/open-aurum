// clearLocalBitmap @ 0002b460

void clearLocalBitmap(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  code *pcVar2;
  undefined4 *puVar3;
  
  puVar3 = *(undefined4 **)(DAT_0002b48c + 0x2b470);
  pcVar2 = *(code **)(**(int **)(DAT_0002b488 + 0x2b46c) + 0x10);
  (*pcVar2)(*(int **)(DAT_0002b488 + 0x2b46c),puVar3,0,pcVar2,param_4);
  piVar1 = (int *)*puVar3;
  (**(code **)(*piVar1 + 0x5c))(piVar1,param_1);
  return;
}

