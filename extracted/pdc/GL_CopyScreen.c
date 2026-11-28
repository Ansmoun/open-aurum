// GL_CopyScreen @ 0007de90

undefined4 * GL_CopyScreen(undefined4 param_1,int param_2,int param_3,int param_4)

{
  void *__s;
  int iVar1;
  int iVar2;
  void *__s_00;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  size_t sVar6;
  void *__dest;
  int local_2c;
  void *local_24;
  
  sVar6 = param_3 * param_4 * 4;
  __s = malloc(sVar6);
  memset(__s,0,sVar6);
  glReadPixels(param_1,(**(int **)(DAT_0007dffc + 0x7dec0) - param_2) - param_4,param_3,param_4,
               DAT_0007e004,DAT_0007e000,__s);
  iVar1 = FUN_0007c794(param_3);
  iVar2 = FUN_0007c794(param_4);
  sVar6 = iVar1 * iVar2 * 4;
  __s_00 = malloc(sVar6);
  memset(__s_00,0,sVar6);
  local_24 = (void *)((int)__s + param_3 * 4 * (param_4 + -1));
  __dest = __s_00;
  for (local_2c = 0; local_2c < param_4; local_2c = local_2c + 1) {
    memcpy(__dest,local_24,param_3 * 4);
    __dest = (void *)((int)__dest + iVar1 * 4);
    local_24 = (void *)((int)local_24 + param_3 * -4);
  }
  free(__s);
  puVar3 = malloc(0x1c);
  puVar3[1] = iVar1;
  puVar3[2] = iVar2;
  puVar3[5] = param_3;
  puVar3[6] = param_4;
  uVar4 = __floatsisf(param_3);
  uVar5 = __floatunsisf(iVar1);
  uVar4 = __divsf3(uVar4,uVar5);
  puVar3[3] = uVar4;
  uVar4 = __floatsisf(param_4);
  uVar5 = __floatunsisf(iVar2);
  uVar4 = __divsf3(uVar4,uVar5);
  puVar3[4] = uVar4;
  glGenTextures(1,puVar3);
  glBindTexture(DAT_0007e008,*puVar3);
  glTexParameteri(DAT_0007e008,0x2800,DAT_0007e00c);
  glTexParameteri(DAT_0007e008,DAT_0007e010,DAT_0007e00c);
  glTexParameteri(DAT_0007e008,DAT_0007e014,DAT_0007e018);
  glTexParameteri(DAT_0007e008,DAT_0007e01c,DAT_0007e018);
  glTexEnvi(0x2300,0x2200,0x2100);
  glTexImage2D(DAT_0007e008,0,DAT_0007e004,iVar1,iVar2,0,DAT_0007e004,DAT_0007e000,__s_00);
  free(__s_00);
  return puVar3;
}

