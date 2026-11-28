// createParticleObject @ 00077b50

undefined8
createParticleObject(uint param_1,uint param_2,undefined1 param_3,uint param_4,undefined1 param_5)

{
  undefined1 uVar1;
  uint *puVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  int *piVar6;
  uint uVar7;
  uint local_20;
  
  uVar3 = 0;
  piVar6 = (int *)(*(int *)(DAT_00077c00 + 0x77b60) + 0xc);
  do {
    if (*piVar6 < 0) {
      puVar2 = (uint *)(*(int *)(DAT_00077c00 + 0x77b60) + uVar3 * 0x660);
      puVar2[3] = uVar3;
      puVar4 = *(uint **)(DAT_00077c04 + 0x77b7a);
      local_20 = *puVar4;
      if (-1 < (int)local_20) {
        *(uint **)(local_20 * 4 + *(int *)(DAT_00077c08 + 0x77b9a)) = puVar2;
        *puVar4 = local_20 + 1;
        iVar5 = DAT_00077c0c;
        if ((int)(local_20 + 1) < 0x19) {
          puVar2[1] = param_4;
          iVar5 = *(int *)(iVar5 + 0x77bb2);
          *(undefined1 *)(puVar2 + 2) = param_3;
          iVar5 = iVar5 + param_4 * 0x1c;
          uVar7 = *(uint *)(iVar5 + 0x10);
          puVar2[4] = param_1;
          uVar3 = *(uint *)(iVar5 + 0x14);
          *puVar2 = uVar7;
          puVar2[5] = param_2;
          puVar2[7] = uVar3;
          *(undefined1 *)((int)puVar2 + 0x19) = param_5;
          if ((0xc < uVar7) || (uVar1 = 1, (1 << (uVar7 & 0xff) & 0x1e80U) == 0)) {
            uVar1 = 2;
          }
          puVar4 = puVar2;
          for (iVar5 = 0; iVar5 < (int)uVar3; iVar5 = iVar5 + 1) {
            *(undefined1 *)(puVar4 + 8) = uVar1;
            puVar4 = puVar4 + 10;
          }
          uVar3 = puVar2[3];
          goto LAB_00077bfc;
        }
      }
      break;
    }
    uVar3 = uVar3 + 1;
    piVar6 = piVar6 + 0x198;
    local_20 = param_1;
  } while (uVar3 != 0x18);
  uVar3 = 0xffffffff;
LAB_00077bfc:
  return CONCAT44(local_20,uVar3);
}

