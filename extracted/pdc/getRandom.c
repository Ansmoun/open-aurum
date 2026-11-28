// getRandom @ 0007baf4

undefined8 getRandom(int param_1)

{
  uint uVar1;
  uint uVar2;
  time_t tVar3;
  undefined4 uVar4;
  uint uVar5;
  int extraout_r1;
  uint *puVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  
  puVar6 = (uint *)(DAT_0007bb74 + 0x7bb00);
  uVar10 = *puVar6;
  iVar7 = DAT_0007bb78 + 0x7bb04;
  uVar1 = *(uint *)(uVar10 * 4 + iVar7);
  uVar5 = *(uint *)((uVar10 + 0xd & 0xf) * 4 + iVar7);
  uVar1 = uVar1 ^ uVar1 << 0x10 ^ uVar5;
  uVar9 = uVar5 << 0xf ^ uVar1;
  uVar5 = uVar5 ^ uVar5 >> 0xb;
  uVar2 = uVar5 ^ uVar9;
  uVar8 = uVar10 + 0xf & 0xf;
  *(uint *)(uVar10 * 4 + iVar7) = uVar2;
  iVar11 = uVar8 * 4;
  *puVar6 = uVar8;
  uVar8 = *(uint *)(iVar11 + iVar7);
  uVar2 = uVar8 << 2 ^ uVar8 ^ uVar9 ^ uVar2 ^ uVar1 << 0x12 ^ uVar5 << 0x1c ^
          uVar2 << 5 & DAT_0007bb7c;
  uVar1 = 0;
  *(uint *)(iVar11 + iVar7) = uVar2;
  if (0 < param_1) {
    tVar3 = time((time_t *)0x0);
    srand48(tVar3 + uVar2);
    uVar4 = urand();
    __aeabi_idivmod(uVar4,param_1);
    uVar1 = extraout_r1 + (extraout_r1 >> 0x1f) ^ extraout_r1 >> 0x1f;
  }
  return CONCAT44(param_1,uVar1);
}

