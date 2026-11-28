// JNI_StopBGMSound @ 0002c554

void JNI_StopBGMSound(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 in_r3;
  undefined4 *puVar4;
  
  iVar1 = DAT_0002c5a8;
  piVar2 = *(int **)(DAT_0002c5a8 + 0x2c55c);
  if (piVar2 != (int *)0x0) {
    puVar4 = *(undefined4 **)(DAT_0002c5ac + 0x2c56a);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar4,0,*(code **)(*piVar2 + 0x10),in_r3);
    iVar3 = *(int *)(iVar1 + 0x2c560);
    if (iVar3 != 0) {
      iVar3 = (**(code **)(*(int *)*puVar4 + 0x1c4))
                        ((int *)*puVar4,iVar3,DAT_0002c5b0 + 0x2c586,DAT_0002c5b4 + 0x2c588);
      **(int **)(DAT_0002c5b8 + 0x2c592) = iVar3;
      if (iVar3 != 0) {
        (**(code **)(*(int *)*puVar4 + 0x234))
                  ((int *)*puVar4,*(undefined4 *)(iVar1 + 0x2c560),iVar3);
      }
    }
  }
  return;
}

