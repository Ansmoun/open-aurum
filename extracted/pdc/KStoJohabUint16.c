// KStoJohabUint16 @ 00071e20

undefined2 KStoJohabUint16(uint param_1)

{
  undefined2 uVar1;
  
  uVar1 = 0;
  if ((((param_1 >> 8) + 0x50 & 0xff) < 0x19) && (((param_1 & 0xff) + 0x5f & 0xff) < 0x5e)) {
    uVar1 = *(undefined2 *)
             (((param_1 >> 8) * 0x5e + (param_1 & 0xff) + DAT_00071e60) * 2 +
             *(int *)(DAT_00071e5c + 0x71e50));
  }
  return uVar1;
}

