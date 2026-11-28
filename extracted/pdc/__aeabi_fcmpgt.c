// __aeabi_fcmpgt @ 0007f9ac

bool __aeabi_fcmpgt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfrcmple();
  return !(bool)in_CY;
}

