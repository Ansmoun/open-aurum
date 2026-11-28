// drawHeroBuffIcon @ 00067e50

void drawHeroBuffIcon(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int local_20;
  
  iVar4 = DAT_00067f08 + 0x67e5c;
  piVar6 = *(int **)(iVar4 + DAT_00067f0c);
  iVar5 = 0;
  local_20 = 0;
  iVar3 = *(int *)(iVar4 + DAT_00067f10);
  do {
    iVar2 = *piVar6;
    piVar6 = piVar6 + 1;
    cVar1 = *(char *)(iVar3 + iVar2 * 0x1a + 4);
    if (cVar1 < '\x01') {
LAB_00067eac:
      if ((0 < (int)*(char *)(*(int *)(iVar4 + DAT_00067f14) + iVar2) +
               (int)*(char *)(*(int *)(iVar4 + DAT_00067f18) + iVar2)) &&
         (iVar2 = __divsi3(*(int *)(param_1 + 0x20) * 0x28,100), *(int *)(param_1 + 0x1c) <= iVar2))
      {
LAB_00067ed0:
        GRP_DrawSubImage(2,local_20 * 0x14 + 0x41,0x12,0x12,
                         *(undefined4 *)(*(int *)(iVar4 + DAT_00067f1c) + 8),iVar5,0,0,0);
        local_20 = local_20 + 1;
      }
    }
    else if (cVar1 < '\x03') {
      iVar2 = checkActivatedSkillBuff(param_1);
      if (iVar2 != 0) goto LAB_00067ed0;
    }
    else {
      if (cVar1 != '\x03') goto LAB_00067eac;
      iVar2 = getUnitAffectedBuffIndex(iVar2);
      if (*(char *)(param_1 + iVar2 * 0xc + 0x1a8) != '\0') goto LAB_00067ed0;
    }
    iVar5 = iVar5 + 0x12;
    if (iVar5 == 0x18c) {
      return;
    }
  } while( true );
}

