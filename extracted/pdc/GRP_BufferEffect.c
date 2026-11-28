// GRP_BufferEffect @ 00079968

void GRP_BufferEffect(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = GRP_GetAlpha();
  iVar2 = *(int *)(DAT_00079990 + 0x79976);
  *(int *)(iVar2 + 4) = iVar1;
  *(int *)(iVar2 + 8) = 0x20 - iVar1;
  GRP_SetScale(0);
  GRP_SetAlpha(0xff);
  GRP_SetFlipType(0);
  return;
}

