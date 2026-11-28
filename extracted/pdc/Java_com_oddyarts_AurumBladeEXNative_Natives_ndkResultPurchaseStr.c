// Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseStr @ 0002b3f4

undefined8
Java_com_oddyarts_AurumBladeEXNative_Natives_ndkResultPurchaseStr
          (int *param_1,undefined4 param_2,undefined4 param_3)

{
  char *__src;
  size_t __n;
  char *__dest;
  int iVar1;
  int *piVar2;
  
  piVar2 = param_1;
  __src = (char *)(**(code **)(*param_1 + 0x2e0))
                            (param_1,param_3,0,*(code **)(*param_1 + 0x2e0),param_1,param_2,param_3)
  ;
  __n = (**(code **)(*param_1 + 0x2ac))(param_1,param_3);
  __dest = malloc(__n + 1);
  strncpy(__dest,__src,__n);
  iVar1 = *param_1;
  __dest[__n] = '\0';
  (**(code **)(iVar1 + 0x300))(param_1,param_3,__src,2);
  (**(code **)(*param_1 + 0x5c))(param_1,param_3);
  handlePurchaseResultOK(__dest,0xffffffff);
  free(__dest);
  return CONCAT44(__src,piVar2);
}

