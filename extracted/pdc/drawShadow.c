// drawShadow @ 00056f3c

void drawShadow(char *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int extraout_r1;
  uint uVar3;
  int iVar4;
  byte bVar5;
  undefined4 uVar6;
  
  iVar4 = DAT_0005706c + 0x56f4c;
  if ((((param_1 != (char *)0x0) && (**(int **)(iVar4 + DAT_00057070) != 3)) &&
      ((**(int **)(iVar4 + DAT_00057070) != 2 || (**(char **)(iVar4 + DAT_00057074) != '\0')))) &&
     (((iVar1 = isThisPortalUnit(param_1), iVar1 == 0 && (*(short *)(param_1 + 2) != 0x81)) &&
      (*(short *)(param_1 + 2) != 0x4a)))) {
    bVar5 = 0;
    if (*(short *)(param_1 + 0xa6) == 1) {
      iVar1 = getEnemyType(param_1);
      if (iVar1 == 4) {
        bVar5 = 5;
      }
      else if (iVar1 == 2) {
        if (param_1[0x96] == '\x04') {
          return;
        }
        bVar5 = 5;
      }
      else {
        bVar5 = -(iVar1 == 1) & 5;
      }
    }
    if (param_1[0x82] == '\0') {
      if (param_1[0xc9] == '\x03') {
        GRP_SetAlpha(100);
      }
      GRP_SetColor(0);
      GRP_SetScale(bVar5);
      uVar2 = **(undefined4 **)(iVar4 + DAT_00057078);
      uVar6 = 1;
    }
    else {
      __aeabi_idivmod((int)*param_1 + **(int **)(iVar4 + DAT_0005707c),0x14);
      if (extraout_r1 < 10) {
        iVar1 = extraout_r1 * 10 + 100;
      }
      else {
        iVar1 = extraout_r1 * -10 + 300;
      }
      GRP_SetAlpha(iVar1);
      iVar1 = 0;
      uVar3 = (byte)param_1[0x82] - 2 & 0xff;
      if (uVar3 < 3) {
        iVar1 = (int)*(char *)(DAT_00057080 + 0x57062 + uVar3);
      }
      uVar2 = *(undefined4 *)(iVar1 * 4 + *(int *)(iVar4 + DAT_00057084));
      uVar6 = 0;
      param_3 = param_3 + -5;
    }
    GRP_DrawImageEX(uVar2,param_2,param_3,4,uVar6,1);
  }
  return;
}

