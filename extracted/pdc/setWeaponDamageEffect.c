// setWeaponDamageEffect @ 00058d38

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00058ec8) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00058e66) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00058f30) */
/* WARNING: Removing unreachable block (ram,0x00058ec8) */
/* WARNING: Removing unreachable block (ram,0x00058e66) */
/* WARNING: Removing unreachable block (ram,0x00058f30) */

void setWeaponDamageEffect(int param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  short *psVar6;
  undefined4 uVar7;
  int iVar8;
  short *psVar9;
  int local_24;
  int local_20;
  int local_1c;
  
  if (param_1 == 0) {
    return;
  }
  iVar3 = 0x9f;
  if (param_3 == 0) {
    iVar3 = 0xd4;
  }
  iVar3 = (int)*(short *)(*(int *)(DAT_00058f9c + 0x58d4e) + iVar3 * 2);
  if (iVar3 < 0) {
    return;
  }
  if (param_4 == 0) {
    if (param_3 == 0) {
      local_24 = *(int *)(param_1 + 0x58);
      iVar4 = __divsi3(local_24 * *(short *)(param_2 + 0x66),DAT_00058fa0);
      local_24 = local_24 + iVar4;
      local_20 = *(int *)(param_1 + 0x54);
      iVar4 = __divsi3(local_20 * *(short *)(param_2 + 100),DAT_00058fa0);
      local_20 = local_20 + iVar4;
      local_1c = *(int *)(param_1 + 0x5c);
      iVar4 = __divsi3(local_1c * *(short *)(param_2 + 0x68),DAT_00058fa0);
      iVar8 = *(int *)(param_1 + 0x60);
      local_1c = local_1c + iVar4;
    }
    else {
      local_24 = *(int *)(param_1 + 0x48);
      iVar4 = __divsi3(local_24 * *(short *)(param_2 + 0x66),DAT_00058fa0);
      local_24 = local_24 + iVar4;
      local_20 = *(int *)(param_1 + 0x44);
      iVar4 = __divsi3(local_20 * *(short *)(param_2 + 100),DAT_00058fa0);
      local_20 = local_20 + iVar4;
      local_1c = *(int *)(param_1 + 0x4c);
      iVar4 = __divsi3(local_1c * *(short *)(param_2 + 0x68),DAT_00058fa0);
      local_1c = local_1c + iVar4;
      iVar8 = *(int *)(param_1 + 0x50);
    }
    iVar4 = __divsi3(iVar8 * *(short *)(param_2 + 0x6a),DAT_00058fa0);
    if (local_24 < 1) {
      local_24 = 0;
      param_4 = 0;
    }
    else {
      param_4 = 3;
    }
    if (local_24 < local_20) {
      param_4 = 4;
      local_24 = local_20;
    }
    if (local_24 < local_1c) {
      param_4 = 1;
      local_24 = local_1c;
    }
    if (local_24 < iVar8 + iVar4) {
      param_4 = 2;
    }
  }
  iVar3 = iVar3 * 9;
  if (8 < *(byte *)(iVar3 + *(int *)(DAT_00058fa4 + 0x58e34))) {
    return;
  }
  uVar5 = 1 << (uint)*(byte *)(iVar3 + *(int *)(DAT_00058fa4 + 0x58e34));
  if ((uVar5 & 0x180) == 0) {
    if ((uVar5 & 0x70) != 0) {
      setShake(4,4);
      psVar6 = (short *)(param_2 + 0x92);
      if (3 < param_4 - 1U) {
        iVar3 = (int)*psVar6;
        uVar7 = 8;
        iVar4 = *(short *)(param_2 + 0x94) + -0xf;
        goto LAB_00058f92;
      }
      psVar9 = (short *)(param_2 + 0x94);
      switch(param_4) {
      case 1:
        goto switchD_00058e66_caseD_1;
      case 2:
        iVar3 = (int)*psVar6;
        iVar4 = *psVar9 + -0xf;
        uVar7 = 0x11;
        break;
      case 3:
        sVar1 = *psVar6;
        sVar2 = *psVar9;
        goto LAB_00058ed8;
      case 4:
        iVar3 = (int)*psVar6;
        iVar4 = *psVar9 + -0xf;
        uVar7 = 0x10;
      }
      goto LAB_00058f92;
    }
    if ((uVar5 & 0xf) == 0) {
      return;
    }
    psVar6 = (short *)(param_2 + 0x92);
    if (3 < param_4 - 1U) {
      iVar3 = (int)*psVar6;
      uVar7 = 7;
      iVar4 = *(short *)(param_2 + 0x94) + -0xf;
      goto LAB_00058f92;
    }
    psVar9 = (short *)(param_2 + 0x94);
    switch(param_4) {
    case 1:
switchD_00058e66_caseD_1:
      sVar1 = *(short *)(param_2 + 0x92);
      iVar4 = *(short *)(param_2 + 0x94) + -0xf;
      goto LAB_00058f64;
    case 2:
      iVar3 = (int)*psVar6;
      iVar4 = *psVar9 + -0xf;
      uVar7 = 0xf;
      break;
    case 3:
      sVar1 = *psVar6;
      sVar2 = *psVar9;
LAB_00058ed8:
      iVar4 = sVar2 + -0xf;
      goto LAB_00058f40;
    case 4:
      iVar3 = (int)*psVar6;
      iVar4 = *psVar9 + -0xf;
      uVar7 = 0xe;
    }
  }
  else {
    psVar6 = (short *)(param_2 + 0x92);
    if (3 < param_4 - 1U) {
      iVar3 = (int)*psVar6;
      iVar4 = (int)*(short *)(param_2 + 0x94);
      uVar7 = 9;
      goto LAB_00058f92;
    }
    psVar9 = (short *)(param_2 + 0x94);
    switch(param_4) {
    case 1:
      sVar1 = *psVar6;
      iVar4 = (int)*psVar9;
LAB_00058f64:
      iVar3 = (int)sVar1;
      uVar7 = 0xd;
      break;
    case 2:
      iVar3 = (int)*psVar6;
      iVar4 = (int)*psVar9;
      uVar7 = 0x13;
      break;
    case 3:
      sVar1 = *psVar6;
      iVar4 = (int)*psVar9;
LAB_00058f40:
      iVar3 = (int)sVar1;
      uVar7 = 0xc;
      break;
    case 4:
      iVar3 = (int)*psVar6;
      iVar4 = (int)*psVar9;
      uVar7 = 0x12;
    }
  }
LAB_00058f92:
  createParticleObject(iVar3,iVar4,1,uVar7,0);
  return;
}

