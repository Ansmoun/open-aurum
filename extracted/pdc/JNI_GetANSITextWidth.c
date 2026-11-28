// JNI_GetANSITextWidth @ 0002bc2c

undefined4 JNI_GetANSITextWidth(char *param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  size_t sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 local_28;
  
  iVar1 = DAT_0002bce4;
  piVar2 = *(int **)(DAT_0002bce4 + 0x2bc38);
  if (piVar2 == (int *)0x0) {
    __android_log_print(4,DAT_0002bce8 + 0x2bc48,DAT_0002bcec + 0x2bc4a,param_1);
  }
  else {
    puVar7 = *(undefined4 **)(DAT_0002bcf0 + 0x2bc5a);
    (**(code **)(*piVar2 + 0x10))(piVar2,puVar7,0);
    iVar6 = *(int *)(iVar1 + 0x2bc3c);
    if (iVar6 != 0) {
      iVar6 = (**(code **)(*(int *)*puVar7 + 0x1c4))
                        ((int *)*puVar7,iVar6,DAT_0002bcf4 + 0x2bc78,DAT_0002bcf8 + 0x2bc7a);
      piVar2 = *(int **)(DAT_0002bcfc + 0x2bc80);
      *piVar2 = iVar6;
      if (iVar6 == 0) {
        return local_28;
      }
      sVar3 = strlen(param_1);
      uVar4 = (**(code **)(*(int *)*puVar7 + 0x2c0))((int *)*puVar7,sVar3);
      (**(code **)(*(int *)*puVar7 + 0x340))((int *)*puVar7,uVar4,0,sVar3,param_1);
      uVar5 = (**(code **)(*(int *)*puVar7 + 0x204))
                        ((int *)*puVar7,*(undefined4 *)(iVar1 + 0x2bc3c),*piVar2,uVar4,param_2);
      (**(code **)(*(int *)*puVar7 + 0x5c))((int *)*puVar7,uVar4);
      return uVar5;
    }
  }
  return 0xffffffff;
}

