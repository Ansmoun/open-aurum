// drawRedRushBeam @ 00077158

undefined8 drawRedRushBeam(undefined4 param_1,uint param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar1 = *(undefined4 **)(DAT_00077188 + 0x77164);
  puVar2 = *(undefined4 **)(DAT_0007718c + 0x77166);
  if ((param_2 & 1) != 0) {
    GRP_SetFlipType(3);
  }
  uVar3 = 7;
  uVar4 = 1;
  GRP_DrawImageEX(param_1,*puVar1,*puVar2,4,7,1,param_3);
  return CONCAT44(uVar4,uVar3);
}

