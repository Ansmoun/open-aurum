// Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged @ 0002b338

undefined8
Java_com_oddyarts_AurumBladeEXNative_Natives_ndkSurfaceChanged
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  __android_log_print(4,DAT_0002b380 + 0x2b346,DAT_0002b384 + 0x2b34a,param_3,param_4,param_2,
                      param_3);
  puVar2 = *(undefined4 **)(DAT_0002b390 + 0x2b35e);
  puVar1 = *(undefined4 **)(DAT_0002b38c + 0x2b35c);
  GL_Init(*puVar1,*puVar2,**(undefined4 **)(DAT_0002b388 + 0x2b358),
          **(undefined4 **)(DAT_0002b394 + 0x2b368));
  GL_SetClip(0,0,*puVar1,*puVar2);
  return CONCAT44(param_2,param_4);
}

