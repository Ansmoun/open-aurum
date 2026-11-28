// drawProcessingPopup @ 00037c34

void drawProcessingPopup(char *param_1,int param_2)

{
  uchar param5;
  uchar param4;
  uchar param3;
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  char acStack_3c [32];
  int local_1c;
  
  piVar2 = *(int **)(DAT_00037ce8 + 0x37c40);
  local_1c = *piVar2;
  iVar4 = **(int **)(DAT_00037cec + 0x37c4e);
  iVar3 = **(int **)(DAT_00037cf0 + 0x37c58);
  uVar1 = **(uint **)(DAT_00037cf4 + 0x37c64);
  drawGameUIBox(iVar4 + -0x50,iVar3 + -0x3a,0xa0,0x75,0,1);
  if (param_1 == (char *)0x0) goto LAB_00037cbc;
  uVar1 = uVar1 & 3;
  if (uVar1 == 0) {
    param3 = ' ';
LAB_00037cd4:
    param4 = ' ';
LAB_00037c90:
    param5 = ' ';
  }
  else {
    if (uVar1 == 1) {
      param3 = '.';
      goto LAB_00037cd4;
    }
    param4 = '.';
    if (uVar1 != 3) {
      param3 = '.';
      param4 = '.';
      goto LAB_00037c90;
    }
    param3 = '.';
    param5 = '.';
  }
  sprintf(acStack_3c,(char *)(DAT_00037cf8 + 0x37ca2),param_1,param3,param4,param5);
  GRP_SetColor(DAT_00037cfc);
  GL_DrawString(acStack_3c,iVar4 + 5,iVar3 + -0xf,4);
LAB_00037cbc:
  if (param_2 != 0) {
    drawProcessingAni(iVar4,iVar3 + 0x19);
  }
  if (local_1c != *piVar2) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

