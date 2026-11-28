// clearMyField @ 00068cd8

void clearMyField(int param_1)

{
  *(undefined1 *)(param_1 + 0x96) = 4;
  *(undefined1 *)(param_1 + 0x98) = 0xff;
  *(undefined2 *)(param_1 + 0xa0) = 0;
  *(undefined2 *)(param_1 + 0xa2) = 0xffff;
  *(undefined4 *)(param_1 + 0xc0) = 0;
  *(undefined4 *)(param_1 + 0xc4) = 0;
  *(undefined1 *)(param_1 + 200) = 0xff;
  *(undefined2 *)(param_1 + 2) = 0xffff;
  *(undefined1 *)(param_1 + 0xd8) = 0;
  if (-1 < *(int *)(param_1 + 0x1dc)) {
    freeParticleObjectUsingIndex();
  }
  *(undefined4 *)(param_1 + 0x1dc) = 0xffffffff;
  return;
}

