// printf @ 0002ad7c

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int printf(char *__format,...)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_printf_00089f0c)(__format);
  return iVar1;
}

