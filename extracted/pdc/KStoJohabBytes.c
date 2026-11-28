// KStoJohabBytes @ 00071de0

undefined2 KStoJohabBytes(byte *param_1)

{
  undefined2 uVar1;
  
  uVar1 = 0;
  if (((*param_1 + 0x50 & 0xff) < 0x19) && ((param_1[1] + 0x5f & 0xff) < 0x5e)) {
    uVar1 = *(undefined2 *)
             (((uint)*param_1 * 0x5e + (uint)param_1[1] + DAT_00071e1c) * 2 +
             *(int *)(DAT_00071e18 + 0x71e0e));
  }
  return uVar1;
}

