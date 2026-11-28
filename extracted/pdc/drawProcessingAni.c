// drawProcessingAni @ 00071c98

void drawProcessingAni(int param_1,int param_2)

{
  int *piVar1;
  int extraout_r1;
  int extraout_r1_00;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 local_94 [7];
  int local_78 [12];
  int local_48 [13];
  
  local_78[0] = *(int *)(DAT_00071d8c + 0x71cb4);
  local_78[1] = *(undefined4 *)(DAT_00071d8c + 0x71cb8);
  local_78[2] = *(undefined4 *)(DAT_00071d8c + 0x71cbc);
  local_78[3] = *(undefined4 *)(DAT_00071d8c + 0x71cc0);
  local_78[4] = *(undefined4 *)(DAT_00071d8c + 0x71cc4);
  local_78[5] = *(undefined4 *)(DAT_00071d8c + 0x71cc8);
  local_78[6] = *(undefined4 *)(DAT_00071d8c + 0x71ccc);
  local_78[7] = *(undefined4 *)(DAT_00071d8c + 0x71cd0);
  local_78[8] = *(undefined4 *)(DAT_00071d8c + 0x71cd4);
  local_78[9] = *(undefined4 *)(DAT_00071d8c + 0x71cd8);
  local_78[10] = *(undefined4 *)(DAT_00071d8c + 0x71cdc);
  local_78[0xb] = *(undefined4 *)(DAT_00071d8c + 0x71ce0);
  local_48[0] = *(int *)(DAT_00071d8c + 0x71ce4);
  local_48[1] = *(undefined4 *)(DAT_00071d8c + 0x71ce8);
  local_48[2] = *(undefined4 *)(DAT_00071d8c + 0x71cec);
  local_48[3] = *(undefined4 *)(DAT_00071d8c + 0x71cf0);
  local_48[4] = *(undefined4 *)(DAT_00071d8c + 0x71cf4);
  local_48[5] = *(undefined4 *)(DAT_00071d8c + 0x71cf8);
  local_48[6] = *(undefined4 *)(DAT_00071d8c + 0x71cfc);
  local_48[7] = *(undefined4 *)(DAT_00071d8c + 0x71d00);
  local_48[8] = *(undefined4 *)(DAT_00071d8c + 0x71d04);
  local_48[9] = *(undefined4 *)(DAT_00071d8c + 0x71d08);
  local_48[10] = *(undefined4 *)(DAT_00071d8c + 0x71d0c);
  local_48[0xb] = *(undefined4 *)(DAT_00071d8c + 0x71d10);
  local_94[0] = *(undefined4 *)(DAT_00071d8c + 0x71d14);
  local_94[1] = *(undefined4 *)(DAT_00071d8c + 0x71d18);
  local_94[2] = *(undefined4 *)(DAT_00071d8c + 0x71d1c);
  local_94[3] = *(undefined4 *)(DAT_00071d8c + 0x71d20);
  local_94[4] = *(undefined4 *)(DAT_00071d8c + 0x71d24);
  local_94[5] = *(undefined4 *)(DAT_00071d8c + 0x71d28);
  local_94[6] = *(undefined4 *)(DAT_00071d8c + 0x71d2c);
  piVar2 = (int *)(DAT_00071d90 + 0x71cf2);
  iVar4 = 0;
  __aeabi_idivmod(**(undefined4 **)(DAT_00071d94 + 0x71cf6),0x18);
  iVar3 = *piVar2;
  do {
    piVar2 = (int *)((int)local_78 + iVar4);
    piVar1 = (int *)((int)local_48 + iVar4);
    iVar4 = iVar4 + 4;
    GRP_DrawSubImage(param_1 - *piVar2,param_2 - *piVar1,4,4,*(undefined4 *)(iVar3 + 0x54),0,0,4,1);
  } while (iVar4 != 0x30);
  GRP_SetColor(DAT_00071d98);
  iVar4 = 0;
  do {
    __aeabi_idivmod(iVar4 + extraout_r1 / 2,0xc);
    GRP_SetAlpha(local_94[iVar4]);
    iVar4 = iVar4 + 1;
    GRP_DrawSubImage(param_1 - local_78[extraout_r1_00],param_2 - local_48[extraout_r1_00],4,4,
                     *(undefined4 *)(iVar3 + 0x54),4,0,4,1);
  } while (iVar4 != 7);
  return;
}

