// getUTFSTR @ 0002bde0

char * getUTFSTR(char *param_1)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char *__src;
  int *piVar6;
  undefined4 *puVar7;
  char *local_24;
  
  iVar1 = DAT_0002bee8;
  piVar6 = *(int **)(DAT_0002bee8 + 0x2bdec);
  if (piVar6 == (int *)0x0) {
    __android_log_print(4,DAT_0002beec + 0x2bdfa,DAT_0002bef0 + 0x2bdfc,param_1);
    local_24 = (char *)0x0;
  }
  else {
    puVar7 = *(undefined4 **)(DAT_0002bef4 + 0x2be0e);
    (**(code **)(*piVar6 + 0x10))(piVar6,puVar7,0);
    local_24 = *(char **)(iVar1 + 0x2bdf0);
    if (local_24 != (char *)0x0) {
      iVar2 = (**(code **)(*(int *)*puVar7 + 0x1c4))
                        ((int *)*puVar7,local_24,DAT_0002bef8 + 0x2be30,DAT_0002befc + 0x2be32);
      piVar6 = *(int **)(DAT_0002bf00 + 0x2be3a);
      *piVar6 = iVar2;
      if (iVar2 != 0) {
        sVar3 = strlen(param_1);
        uVar4 = (**(code **)(*(int *)*puVar7 + 0x2c0))((int *)*puVar7,sVar3);
        (**(code **)(*(int *)*puVar7 + 0x340))((int *)*puVar7,uVar4,0,sVar3,param_1);
        uVar5 = (**(code **)(*(int *)*puVar7 + 0x1c8))
                          ((int *)*puVar7,*(undefined4 *)(iVar1 + 0x2bdf0),*piVar6,uVar4);
        __src = (char *)(**(code **)(*(int *)*puVar7 + 0x2e0))((int *)*puVar7,uVar5,0);
        sVar3 = (**(code **)(*(int *)*puVar7 + 0x2ac))((int *)*puVar7,uVar5);
        local_24 = malloc(sVar3 + 1);
        strncpy(local_24,__src,sVar3);
        piVar6 = (int *)*puVar7;
        local_24[sVar3] = '\0';
        (**(code **)(*piVar6 + 0x300))(piVar6,uVar5,__src,2);
        (**(code **)(*(int *)*puVar7 + 0x5c))((int *)*puVar7,uVar5);
        (**(code **)(*(int *)*puVar7 + 0x5c))((int *)*puVar7,uVar4);
      }
    }
  }
  return local_24;
}

