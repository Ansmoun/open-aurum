// GameMainInit @ 00033098

void GameMainInit(void)

{
  undefined4 in_r3;
  
  GL_Init(**(undefined4 **)(DAT_000330c8 + 0x330a0),**(undefined4 **)(DAT_000330cc + 0x330a8),
          **(undefined4 **)(DAT_000330d0 + 0x330b0),**(undefined4 **)(DAT_000330d4 + 0x330b8),in_r3)
  ;
  GL_FontInit();
  startGameInit();
  return;
}

