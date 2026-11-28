// GL_GetColor @ 0007ce5c

void GL_GetColor(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_1 = **(undefined4 **)(GL_GetColor + DAT_0007ce7c + 6);
  *param_2 = **(undefined4 **)(DAT_0007ce80 + 0x7ce6c);
  *param_3 = **(undefined4 **)(DAT_0007ce84 + 0x7ce76);
  return;
}

