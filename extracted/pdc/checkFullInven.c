// checkFullInven @ 00075074

undefined8 checkFullInven(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  
  iVar6 = DAT_00075118 + 0x75080;
  iVar9 = param_1;
  iVar3 = param_2;
  iVar1 = getItemInvenType();
  if (iVar1 == 1) {
    cVar4 = **(char **)(iVar6 + DAT_00075128);
    cVar5 = **(char **)(iVar6 + DAT_00075130);
    iVar1 = DAT_0007512c;
LAB_000750bc:
    uVar8 = *(undefined4 *)(iVar6 + iVar1);
  }
  else {
    if (iVar1 == 2) {
      cVar4 = **(char **)(iVar6 + DAT_00075134);
      cVar5 = **(char **)(iVar6 + DAT_0007513c);
      iVar1 = DAT_00075138;
      goto LAB_000750bc;
    }
    if (iVar1 == 0) {
      cVar4 = **(char **)(iVar6 + DAT_0007511c);
      cVar5 = **(char **)(iVar6 + DAT_00075124);
      iVar1 = DAT_00075120;
      goto LAB_000750bc;
    }
    cVar5 = '\0';
    cVar4 = '\0';
    uVar8 = 0;
  }
  iVar1 = (int)cVar5;
  iVar7 = (int)cVar4;
  if (*(char *)(*(int *)(iVar6 + DAT_00075140) + param_1 * 9 + 5) == '\0') {
    uVar2 = 2;
    if (iVar7 != iVar1) goto LAB_00075116;
    iVar3 = getItemTotalNum(uVar8,iVar7,param_1,iVar1,iVar9,iVar3,param_3);
    iVar1 = getItemTotalCount(uVar8,iVar7,param_1);
    uVar2 = 3;
    if (iVar3 * 0x32 - iVar1 < param_2) goto LAB_00075116;
  }
  else {
    uVar2 = 3;
    if (iVar7 < iVar1 + param_2) goto LAB_00075116;
  }
  uVar2 = 2;
LAB_00075116:
  return CONCAT44(iVar9,uVar2);
}

