// __aeabi_fcmplt @ 0007f970

bool __aeabi_fcmplt(void)

{
  undefined1 in_CY;
  
  __aeabi_cfcmple();
  return !(bool)in_CY;
}

