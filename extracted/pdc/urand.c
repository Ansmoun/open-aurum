// urand @ 0007bace

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* urand() */

uint urand(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = lrand48();
  uVar2 = lrand48();
  uVar3 = lrand48();
  return (uVar3 & 0x7f) << 0x18 | (uVar2 & 0xfff) << 0xc | uVar1 & 0xfff;
}

