// getWeaponStylePointIdx @ 0006b84c

int getWeaponStylePointIdx(void)

{
  char cVar1;
  char cVar2;
  
  cVar2 = -1;
  cVar1 = **(char **)(DAT_0006b874 + 0x6b854);
  if (-1 < cVar1) {
    cVar2 = *(char *)(*(int *)(DAT_0006b878 + 0x6b866) + (int)cVar1) + cVar1 * '\x05';
  }
  return (int)cVar2;
}

