// JNI_IsPlayingBGMSound @ 0002c4e0

undefined4 JNI_IsPlayingBGMSound(void)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 in_r3;
  undefined4 *puVar5;
  
  iVar1 = DAT_0002c540;
  piVar3 = *(int **)(DAT_0002c540 + 0x2c4e8);
  uVar2 = 0;
  if (piVar3 != (int *)0x0) {
    puVar5 = *(undefined4 **)(DAT_0002c544 + 0x2c4f6);
    (**(code **)(*piVar3 + 0x10))(piVar3,puVar5,0,*(code **)(*piVar3 + 0x10),in_r3);
    iVar4 = *(int *)(iVar1 + 0x2c4ec);
    uVar2 = 0;
    if (iVar4 != 0) {
      iVar4 = (**(code **)(*(int *)*puVar5 + 0x1c4))
                        ((int *)*puVar5,iVar4,DAT_0002c548 + 0x2c512,DAT_0002c54c + 0x2c516);
      **(int **)(DAT_0002c550 + 0x2c526) = iVar4;
      uVar2 = 0;
      if (iVar4 != 0) {
        uVar2 = (**(code **)(*(int *)*puVar5 + 0x1d4))
                          ((int *)*puVar5,*(undefined4 *)(iVar1 + 0x2c4ec));
      }
    }
  }
  return uVar2;
}

