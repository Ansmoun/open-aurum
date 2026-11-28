// __divsf3 @ 0007f764

uint __divsf3(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  
  uVar2 = param_1 >> 0x17 & 0xff;
  bVar8 = uVar2 == 0;
  if (!bVar8) {
    param_4 = param_2 >> 0x17 & 0xff;
    bVar8 = param_4 == 0;
  }
  if (!bVar8) {
    bVar8 = uVar2 == 0xff;
  }
  if (!bVar8) {
    bVar8 = param_4 == 0xff;
  }
  if (bVar8) {
    param_4 = param_2 >> 0x17 & 0xff;
    if (uVar2 == 0xff) {
      if ((param_1 & 0x7fffff) != 0) {
LAB_0007f758:
        return param_1 | 0x7fc00000;
      }
      if (param_4 == 0xff) {
        param_1 = param_2;
        goto LAB_0007f758;
      }
    }
    else {
      if (param_4 == 0xff) {
        if ((param_2 & 0x7fffff) == 0) {
LAB_0007f6fc:
          return (param_1 ^ param_2) & 0x80000000;
        }
        param_1 = param_2;
        goto LAB_0007f758;
      }
      if ((param_1 & 0x7fffffff) != 0 && (param_2 & 0x7fffffff) != 0) {
        bVar8 = uVar2 == 0;
        uVar7 = param_1 & 0x80000000;
        while( true ) {
          if (bVar8) {
            param_1 = param_1 << 1;
            bVar8 = (param_1 & 0x800000) == 0;
          }
          if (!bVar8) break;
          uVar2 = uVar2 - 1;
        }
        param_1 = param_1 | uVar7;
        bVar8 = param_4 == 0;
        uVar7 = param_2 & 0x80000000;
        while( true ) {
          if (bVar8) {
            param_2 = param_2 << 1;
            bVar8 = (param_2 & 0x800000) == 0;
          }
          if (!bVar8) break;
          param_4 = param_4 - 1;
        }
        param_2 = param_2 | uVar7;
        goto LAB_0007f77c;
      }
      if ((param_1 & 0x7fffffff) == 0) {
        if ((param_2 & 0x7fffffff) != 0) goto LAB_0007f6fc;
        goto LAB_0007f758;
      }
    }
    param_1 = param_1 ^ param_2;
  }
  else {
LAB_0007f77c:
    iVar3 = uVar2 - param_4;
    if ((param_2 & 0x7fffff) == 0) {
      param_1 = (param_1 ^ param_2) & 0x80000000 | param_1 & 0x7fffff;
      bVar9 = SCARRY4(iVar3,0x7f);
      iVar5 = iVar3 + 0x7f;
      bVar8 = iVar5 == 0;
      iVar6 = iVar5;
      if (!bVar8 && -0x80 < iVar3) {
        bVar9 = SBORROW4(0xff,iVar5);
        iVar6 = -iVar5 + 0xff;
        bVar8 = -iVar5 == -0xff;
      }
      if (!bVar8 && iVar6 < 0 == bVar9) {
        return param_1 | iVar5 * 0x800000;
      }
      param_1 = param_1 | 0x800000;
      uVar2 = 0;
      bVar9 = SBORROW4(iVar5,1);
      uVar4 = iVar3 + 0x7e;
      bVar8 = uVar4 == 0;
      uVar7 = uVar4;
    }
    else {
      uVar1 = (param_2 & 0x7fffff) << 5 | 0x10000000;
      uVar2 = (param_1 & 0x7fffff) << 5 | 0x10000000;
      param_1 = (param_1 ^ param_2) & 0x80000000;
      bVar8 = uVar1 <= uVar2;
      if (!bVar8) {
        uVar2 = uVar2 << 1;
      }
      uVar4 = iVar3 + 0x7d + (uint)bVar8;
      uVar7 = 0x800000;
      do {
        if (uVar1 <= uVar2) {
          uVar2 = uVar2 - uVar1;
          param_1 = param_1 | uVar7;
        }
        if (uVar1 >> 1 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 1);
          param_1 = param_1 | uVar7 >> 1;
        }
        if (uVar1 >> 2 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 2);
          param_1 = param_1 | uVar7 >> 2;
        }
        if (uVar1 >> 3 <= uVar2) {
          uVar2 = uVar2 - (uVar1 >> 3);
          param_1 = param_1 | uVar7 >> 3;
        }
        uVar2 = uVar2 * 0x10;
        bVar8 = uVar2 == 0;
        if (!bVar8) {
          uVar7 = uVar7 >> 4;
          bVar8 = uVar7 == 0;
        }
      } while (!bVar8);
      bVar9 = SBORROW4(uVar4,0xfd);
      bVar8 = uVar4 == 0xfd;
      uVar7 = uVar4 - 0xfd;
      if (uVar4 < 0xfe) {
        uVar7 = param_1 + uVar4 * 0x800000 + (uint)(uVar1 <= uVar2);
        if (uVar2 == uVar1) {
          uVar7 = uVar7 & 0xfffffffe;
        }
        return uVar7;
      }
    }
    if (bVar8 || (int)uVar7 < 0 != bVar9) {
      if ((int)uVar4 < -0x18) {
        return param_1 & 0x80000000;
      }
      uVar1 = (param_1 << 1) >> (-uVar4 & 0xff);
      uVar7 = param_1 << (uVar4 + 0x20 & 0xff);
      uVar4 = (param_1 & 0x80000000 | uVar1 >> 1) + (uint)((byte)uVar1 & 1);
      if (uVar2 == 0 && (uVar7 & 0x7fffffff) == 0) {
        uVar4 = uVar4 & ~(uVar7 >> 0x1f);
      }
      return uVar4;
    }
  }
  return param_1 & 0x80000000 | 0x7f800000;
}

