// loadPlayingImgs @ 000703cc

void loadPlayingImgs(void)

{
  char *__format;
  undefined4 in_r3;
  uint uVar1;
  char *__s;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = *(int *)(DAT_00070438 + 0x703d6);
  do {
    if (*(int *)(iVar3 + iVar2 * 4) == 0) {
      uVar1 = (uint)(char)iVar2;
      __s = *(char **)(DAT_0007043c + 0x703ea);
      if ((uVar1 == 0x49) || (uVar1 == 0x46)) {
        uVar1 = (uint)**(byte **)(DAT_00070440 + 0x703f8);
        if (uVar1 == 1) {
          __format = (char *)(DAT_00070444 + 0x70404);
        }
        else if (uVar1 == 2) {
          __format = (char *)(DAT_00070448 + 0x7040e);
        }
        else {
          __format = (char *)(DAT_0007044c + 0x70414);
        }
      }
      else {
        __format = (char *)(DAT_00070450 + 0x7041a);
      }
      sprintf(__s,__format,iVar2,uVar1,in_r3);
      createImage(iVar3 + iVar2 * 4,__s);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 != 0x4a);
  resetJoyPadTouchdata4iPad();
  return;
}

