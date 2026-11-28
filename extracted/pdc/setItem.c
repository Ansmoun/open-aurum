// setItem @ 00074230

undefined8 setItem(short *param_1,int param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  short *psVar3;
  undefined4 uVar4;
  
  psVar3 = param_1;
  uVar4 = param_3;
  iVar2 = getWeaponItemType(param_2);
  if (iVar2 == -1) {
    param_1[1] = 1;
    iVar2 = DAT_000742c8;
    *param_1 = (short)param_2;
    iVar2 = *(int *)(iVar2 + 0x7426e);
    param_1[8] = 0;
    strcpy((char *)(param_1 + 0x15),(char *)(param_2 * 0x2d + iVar2));
    *(undefined1 *)(param_1 + 2) = 0;
    iVar2 = DAT_000742cc;
    *(char *)(param_1 + 9) = (char)param_3;
    iVar2 = *(int *)(iVar2 + 0x74292);
    param_1[3] = -1;
    param_1[4] = -1;
    param_1[5] = -1;
    *(undefined1 *)(param_1 + 6) = 0;
    param_1[7] = 0;
    uVar1 = *(undefined1 *)(iVar2 + *param_1 * 9 + 1);
    param_1[10] = -1;
    param_1[0xb] = -1;
    *(undefined1 *)(param_1 + 9) = uVar1;
    *(undefined1 *)(param_1 + 0xc) = 0xff;
    *(undefined1 *)((int)param_1 + 0x19) = 0xff;
    *(undefined1 *)(param_1 + 0xd) = 0xff;
    *(undefined1 *)((int)param_1 + 0x1b) = 0xff;
    *(undefined1 *)(param_1 + 0xe) = 0xff;
    *(undefined1 *)((int)param_1 + 0x1d) = 0xff;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
  }
  else {
    setItemLevel(param_1,param_2,param_3,
                 (int)*(short *)(*(int *)(DAT_000742c4 + 0x7424e) + param_2 * 0x1a + 6),psVar3,
                 param_3,uVar4);
  }
  return CONCAT44(param_3,psVar3);
}

