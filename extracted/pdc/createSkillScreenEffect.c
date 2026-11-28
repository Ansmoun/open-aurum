// createSkillScreenEffect @ 00066ad8

undefined8 createSkillScreenEffect(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = DAT_00066b40 + 0x66ae4;
  iVar1 = *(int *)(iVar4 + DAT_00066b48);
  iVar3 = 0;
  do {
    if ((int)*(char *)(*(int *)(iVar4 + DAT_00066b44) + iVar3) == *(int *)(param_1 + 4)) {
      iVar2 = 0;
      do {
        if (*(char *)(iVar1 + iVar2) < 0) goto LAB_00066b3c;
        if (*(char *)(iVar1 + iVar2) == param_2) {
          iVar2 = iVar3 * 5 + iVar2;
          param_1 = (int)*(char *)(iVar2 + *(int *)(iVar4 + DAT_00066b58));
          setScreenEffect(0,0,*(undefined4 *)
                               (*(char *)(iVar2 + *(int *)(iVar4 + DAT_00066b50)) * 4 +
                               *(int *)(iVar4 + DAT_00066b4c)),
                          (int)*(short *)(iVar2 * 2 + *(int *)(iVar4 + DAT_00066b54)),param_1,
                          param_2,param_3);
          goto LAB_00066b3c;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 != 5);
    }
    iVar3 = iVar3 + 1;
    iVar1 = iVar1 + 5;
  } while (iVar3 != 3);
LAB_00066b3c:
  return CONCAT44(param_2,param_1);
}

