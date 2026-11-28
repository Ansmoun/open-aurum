// initEventBoss @ 0006bd5c

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0006bd7c) */
/* WARNING: Removing unreachable block (ram,0x0006bd7c) */

void initEventBoss(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined1 *puVar6;
  undefined2 *puVar7;
  
  puVar6 = *(undefined1 **)(DAT_0006beac + 0x6bd68);
  *puVar6 = 0xe;
  puVar6[1] = 0xe;
  puVar6[2] = 0xe;
  puVar6[3] = 0xe;
  uVar2 = DAT_0006bebc;
  uVar1 = DAT_0006beb8;
  if (5 < param_1 - 0x6fU) goto switchD_0006bd7c_default;
  puVar7 = *(undefined2 **)(DAT_0006beb0 + 0x6bd7c);
  switch(param_1) {
  case 0x6f:
    uVar4 = 0x78;
    uVar3 = (undefined2)DAT_0006beb4;
    *puVar7 = uVar3;
    break;
  case 0x70:
    puVar7[5] = 0x82;
    puVar7[2] = (short)uVar1;
    puVar7[3] = 0x96;
    puVar7[6] = 0x122;
    *puVar7 = 0xf5;
    puVar7[4] = 0xfa;
    puVar7[7] = 10;
    puVar7[8] = 0xfa;
    puVar7[1] = 0x78;
    puVar7[9] = 0x78;
    puVar7[10] = 100;
    puVar7[0xb] = 0xaa;
    puVar7[0xc] = 0x1b8;
    puVar7[0xd] = 0x78;
    puVar7[0xe] = 100;
    puVar7[0xf] = 0xaa;
    goto switchD_0006bd7c_default;
  case 0x71:
    uVar3 = 0xf3;
    *puVar7 = 0xf3;
    uVar4 = 0xb4;
    break;
  case 0x72:
    puVar7[1] = 100;
    puVar7[3] = 0x14;
    puVar7[7] = 0x14;
    puVar7[0xb] = 0x14;
    *puVar7 = 300;
    puVar7[5] = 0x96;
    puVar7[8] = 300;
    puVar7[0xc] = 0x15e;
    puVar7[2] = 0x78;
    puVar7[4] = 0xfa;
    puVar7[6] = 0xdc;
    puVar7[9] = 200;
    puVar7[10] = 0x78;
    puVar7[0xd] = 0xfa;
    uVar5 = 0x28;
    goto LAB_0006be90;
  case 0x73:
    puVar7[2] = 0x118;
    uVar1 = DAT_0006bec0;
    puVar7[3] = 0x78;
    puVar7[7] = 0x78;
    puVar7[0xb] = 0x78;
    *puVar7 = (short)uVar2;
    puVar7[4] = (short)uVar2;
    uVar5 = 0x32;
    puVar7[0xc] = 0x17c;
    puVar7[1] = 0x96;
    puVar7[5] = 0x96;
    puVar7[6] = 0x32;
    puVar7[8] = (short)uVar1;
    puVar7[9] = 0x96;
    puVar7[10] = 0x32;
    uVar4 = 200;
    goto LAB_0006be8e;
  case 0x74:
    puVar7[3] = 0xe6;
    puVar7[4] = 100;
    puVar7[7] = 100;
    puVar7[0xb] = 100;
    *puVar7 = 0xfa;
    puVar7[1] = 0x78;
    puVar7[6] = 0x140;
    puVar7[0xc] = 0x15e;
    uVar5 = 300;
    puVar7[0xd] = 0x50;
    puVar7[2] = 300;
    puVar7[5] = 0xb4;
    puVar7[8] = 0x1a4;
    puVar7[9] = 0xb4;
    puVar7[10] = 300;
    puVar7[0xe] = 0x96;
    goto LAB_0006be92;
  }
  uVar5 = 0x46;
  puVar7[1] = uVar4;
  puVar7[2] = 0x46;
  puVar7[3] = 0x46;
  puVar7[4] = uVar3;
  puVar7[5] = uVar4;
  puVar7[6] = 0x46;
  puVar7[7] = 0x46;
  puVar7[8] = uVar3;
  puVar7[9] = uVar4;
  puVar7[10] = 0x46;
  puVar7[0xb] = 0x46;
  puVar7[0xc] = uVar3;
LAB_0006be8e:
  puVar7[0xd] = uVar4;
LAB_0006be90:
  puVar7[0xe] = uVar5;
LAB_0006be92:
  puVar7[0xf] = uVar5;
switchD_0006bd7c_default:
  **(undefined4 **)(DAT_0006bec4 + 0x6be9e) = 0xffffffff;
  **(undefined4 **)(DAT_0006bec8 + 0x6bea6) = 0xffffffff;
  return;
}

