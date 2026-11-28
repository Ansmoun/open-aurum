// GRP_BufferEffectExceptImage @ 0007a6f8

void GRP_BufferEffectExceptImage(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined1 in_stack_00000014;
  
  puVar2 = *(undefined1 **)(DAT_0007a728 + 0x7a704);
  *puVar2 = in_stack_00000014;
  iVar1 = GRP_GetAlpha();
  *(int *)(puVar2 + 4) = iVar1;
  *(int *)(puVar2 + 8) = 0x20 - iVar1;
  GRP_SetScale(0);
  GRP_SetAlpha(0xff);
  GRP_SetFlipType(0);
  return;
}

