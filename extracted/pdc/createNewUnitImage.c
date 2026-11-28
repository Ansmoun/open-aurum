// createNewUnitImage @ 000534e4

void createNewUnitImage(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int extraout_r1;
  int iVar8;
  undefined4 local_1c [2];
  
  local_1c[0] = 0;
  FILE_GetResourceData(param_2,local_1c);
  iVar1 = UTIL_ByteToInt(local_1c[0],0);
  iVar2 = UTIL_ByteToShort(local_1c[0],iVar1);
  iVar3 = UTIL_ByteToShort(local_1c[0],iVar1 + 2);
  iVar4 = UTIL_ByteToShort(local_1c[0],iVar1 + 4);
  iVar1 = iVar1 + 6;
  iVar8 = 0;
  while( true ) {
    if (iVar2 <= iVar8) break;
    uVar5 = UTIL_ByteToShort(local_1c[0],iVar1);
    uVar6 = UTIL_ByteToShort(local_1c[0],iVar1 + 2);
    __aeabi_idivmod(iVar8,5);
    iVar1 = iVar1 + 4;
    iVar7 = __divsi3(iVar8,5);
    iVar8 = iVar8 + 1;
    GL_CreateSubTextureByImage(param_3,param_1,extraout_r1 * iVar3,iVar7 * iVar4,uVar5,uVar6);
    param_3 = param_3 + 4;
  }
  MC_knlFree();
  return;
}

