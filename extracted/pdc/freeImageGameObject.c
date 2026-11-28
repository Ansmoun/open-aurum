// freeImageGameObject @ 00055e14

void freeImageGameObject(int param_1)

{
  if (*(int *)(param_1 + 4) != 0) {
    GL_DestroyTexture();
    *(undefined4 *)(param_1 + 4) = 0;
  }
  return;
}

