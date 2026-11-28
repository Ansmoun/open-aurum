// GL_MakeTexture @ 0007c8a8

undefined4 GL_MakeTexture(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  void *__s;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  size_t __size;
  void *__dest;
  int local_54;
  int local_30;
  int local_2c;
  int local_28;
  int local_20;
  
  puVar7 = *(undefined4 **)(DAT_0007ca38 + 0x7c8b4);
  iVar1 = AndroidBitmap_getInfo(*puVar7,param_2,&local_2c);
  if (iVar1 < 0) {
    iVar1 = DAT_0007ca3c + 0x7c8cc;
    iVar6 = DAT_0007ca40 + 0x7c8ce;
LAB_0007c8e4:
    __android_log_print(6,iVar1,iVar6);
    return 0;
  }
  iVar1 = AndroidBitmap_lockPixels(*puVar7,param_2,&local_30);
  if (iVar1 < 0) {
    iVar1 = DAT_0007ca44 + 0x7c8e4;
    iVar6 = DAT_0007ca48 + 0x7c8e6;
    goto LAB_0007c8e4;
  }
  iVar6 = FUN_0007c794(local_2c);
  iVar2 = FUN_0007c794(local_28);
  __size = iVar6 * iVar2 * 4;
  __s = malloc(__size);
  memset(__s,0,__size);
  iVar1 = 0;
  __dest = __s;
  for (local_54 = 0; local_54 != local_28; local_54 = local_54 + 1) {
    memcpy(__dest,(void *)(local_30 + iVar1),local_2c * 4);
    __dest = (void *)((int)__dest + iVar6 * 4);
    iVar1 = iVar1 + local_2c * 4;
  }
  puVar3 = malloc(0x1c);
  *param_1 = puVar3;
  puVar3[5] = local_2c;
  puVar3[6] = local_54;
  puVar3[1] = iVar6;
  puVar3[2] = iVar2;
  uVar4 = __floatsisf(local_2c);
  uVar5 = __floatunsisf(iVar6);
  uVar4 = __divsf3(uVar4,uVar5);
  puVar3[3] = uVar4;
  uVar4 = __floatsisf(local_54);
  uVar5 = __floatunsisf(iVar2);
  uVar4 = __divsf3(uVar4,uVar5);
  puVar3[4] = uVar4;
  glGenTextures(1,puVar3);
  glBindTexture(DAT_0007ca4c,*puVar3);
  glTexParameterf(DAT_0007ca4c,0x2800,DAT_0007ca50);
  glTexParameterf(DAT_0007ca4c,DAT_0007ca54,DAT_0007ca58);
  glTexParameterf(DAT_0007ca4c,DAT_0007ca5c,DAT_0007ca60);
  glTexParameterf(DAT_0007ca4c,DAT_0007ca64,DAT_0007ca60);
  glTexEnvf(0x2300,0x2200,DAT_0007ca68);
  if (local_20 == 4) {
    uVar5 = DAT_0007ca74;
    uVar4 = DAT_0007ca70;
  }
  else {
    if (local_20 == 8) {
      uVar4 = DAT_0007ca78;
    }
    else {
      if (local_20 != 1) goto LAB_0007ca1c;
      uVar4 = DAT_0007ca6c;
    }
    uVar5 = DAT_0007ca7c;
  }
  glTexImage2D(DAT_0007ca4c,0,uVar4,iVar6,iVar2,0,uVar4,uVar5,__s);
LAB_0007ca1c:
  AndroidBitmap_unlockPixels(*puVar7,param_2);
  clearLocalBitmap(param_2);
  free(__s);
  return 1;
}

