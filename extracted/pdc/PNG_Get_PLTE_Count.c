// PNG_Get_PLTE_Count @ 0007befc

void PNG_Get_PLTE_Count(void)

{
  undefined4 uVar1;
  
  uVar1 = PNG_ReadInt();
  __divsi3(uVar1,3);
  return;
}

