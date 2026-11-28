// strcmp2 @ 0007c02a

undefined4 strcmp2(undefined4 param_1,char *param_2)

{
  char *__s1;
  int iVar1;
  undefined4 uVar2;
  
  __s1 = (char *)getUTFSTR();
  iVar1 = strcmp(__s1,param_2);
  free(__s1);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

