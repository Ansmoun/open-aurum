// drawHPMPGage @ 00057de0

void drawHPMPGage(int param_1,undefined4 param_2,int param_3,undefined4 param_4,char param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_2c;
  uint local_28;
  int local_20;
  
  iVar1 = 0x43;
  if (param_5 != '\0') {
    iVar1 = 0x4a;
  }
  iVar1 = __divsi3(param_3 * iVar1,param_4);
  local_2c = 0xb;
  if (param_5 != '\0') {
    local_2c = 5;
  }
  if (iVar1 < 3) {
    if (iVar1 < 1) {
      return;
    }
    local_28 = 0;
    local_20 = 0;
  }
  else {
    local_28 = iVar1 - 2U & 1;
    local_20 = (int)(iVar1 - 2U) >> 1;
  }
  iVar2 = *(int *)(DAT_00057eac + 0x57e2e);
  iVar1 = param_1;
  for (iVar3 = 0; iVar3 < local_20; iVar3 = iVar3 + 1) {
    iVar1 = param_1 + iVar3 * 2;
    GRP_DrawSubImage(iVar1,param_2,2,6,*(undefined4 *)(iVar2 + 0x104),0x15,local_2c,0,0);
  }
  iVar3 = iVar1 + 2;
  if (local_28 != 0) {
    GRP_DrawSubImage(iVar3,param_2,1,6,*(undefined4 *)(iVar2 + 0x104),0x15,local_2c,0,0);
    iVar3 = iVar1 + 3;
  }
  GRP_DrawSubImage(iVar3,param_2,2,6,*(undefined4 *)(iVar2 + 0x104),0x17,local_2c,0,0);
  return;
}

