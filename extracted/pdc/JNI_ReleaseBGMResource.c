// JNI_ReleaseBGMResource @ 0002c408

void JNI_ReleaseBGMResource(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_r3;
  undefined4 *puVar4;
  
  iVar1 = DAT_0002c45c;
  piVar2 = *(int **)(DAT_0002c45c + 0x2c410);
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c460 + 0x2c41e);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0,*(code **)(*piVar2 + 0x10),in_r3);
    iVar3 = *(int *)(iVar1 + 0x2c414);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c464 + 0x2c43a,DAT_0002c468 + 0x2c43c);
      **(int **)(DAT_0002c46c + 0x2c446) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c414),iVar3);
      }
    }
  }
  return;
}

