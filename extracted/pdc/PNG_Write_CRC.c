// PNG_Write_CRC @ 0007bf3c

void PNG_Write_CRC(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = PNG_ReadInt();
  uVar2 = PNG_Calculate_CRC(param_1,param_2 + 4,iVar1 + 4);
  PNG_WriteInt(param_1,param_2 + 8 + iVar1,uVar2);
  return;
}

