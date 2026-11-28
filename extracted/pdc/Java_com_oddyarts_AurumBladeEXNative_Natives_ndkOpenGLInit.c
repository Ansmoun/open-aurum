// Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLInit @ 0002b2f0

void Java_com_oddyarts_AurumBladeEXNative_Natives_ndkOpenGLInit(void)

{
  undefined4 in_r3;
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)(DAT_0002b330 + 0x2b302);
  puVar1 = *(undefined4 **)(DAT_0002b32c + 0x2b300);
  GL_Init(*puVar1,*puVar2,**(undefined4 **)(DAT_0002b328 + 0x2b2fc),
          **(undefined4 **)(DAT_0002b334 + 0x2b30c),in_r3);
  GL_SetClip(0,0,*puVar1,*puVar2);
  GameMainInit();
  return;
}

