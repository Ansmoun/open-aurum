// GL_GetSubStringWidth @ 0007c384

void GL_GetSubStringWidth(int param_1,int param_2,size_t param_3,undefined4 param_4)

{
  char *__dest;
  int iVar1;
  int *piVar2;
  byte abStack_7ffffffe [2];
  int aiStack_7ffffffc [536870906];
  
  iVar1 = DAT_0007c3d4;
  piVar2 = *(int **)(DAT_0007c3d8 + 0x7c398);
  *(uint *)((int)aiStack_7ffffffc + DAT_0007c3d4 + 0x7fffffec) =
       (uint)*(byte *)((int)register0x00000054 + DAT_0007c3d4 + 0x214);
  __dest = (char *)((int)aiStack_7ffffffc + DAT_0007c3d4 + 0x7ffffff4);
  *(int *)((int)register0x00000054 + DAT_0007c3d4 + 0x1f8) = *piVar2;
  strncpy(__dest,(char *)(param_1 + param_2),param_3);
  __dest[param_3] = '\0';
  if (*(int *)((int)aiStack_7ffffffc + iVar1 + 0x7fffffec) == 0) {
    JNI_GetUTFTextWidth(__dest,param_4);
  }
  else {
    JNI_GetANSITextWidth();
  }
  if (*(int *)((int)register0x00000054 + iVar1 + 0x1f8) != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

