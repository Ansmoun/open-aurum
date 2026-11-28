// drawParticleObject @ 00078d74

void drawParticleObject(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  int extraout_r1;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int local_3c;
  
  iVar11 = DAT_00078e4c + 0x78d80;
  if (((*(int *)(param_1 + 4) == 6) || (*(int *)(param_1 + 4) == 4)) ||
     (**(char **)(iVar11 + DAT_00078e50) != '\x02')) {
    iVar10 = param_1;
    for (local_3c = 0; local_3c < *(int *)(param_1 + 0x1c); local_3c = local_3c + 1) {
      if (*(char *)(iVar10 + 0x20) == '\x03') {
        iVar5 = *(int *)(iVar10 + 0x3c);
        iVar6 = *(int *)(iVar11 + DAT_00078e54);
        if (*(int *)(iVar5 * 4 + iVar6) != 0) {
          iVar3 = *(int *)(iVar5 * 0x10 + *(int *)(iVar11 + DAT_00078e58));
          iVar12 = *(int *)(iVar11 + DAT_00078e58) + iVar5 * 0x10;
          uVar7 = *(undefined4 *)(iVar12 + 4);
          __aeabi_idivmod(*(undefined4 *)(iVar10 + 0x40),*(undefined4 *)(iVar12 + 8));
          cVar1 = *(char *)(iVar12 + 0xc);
          uVar2 = 0;
          if (cVar1 != '\0') {
            uVar2 = 7;
          }
          iVar12 = *(int *)(iVar10 + 0x24);
          iVar8 = **(int **)(iVar11 + DAT_00078e5c);
          iVar4 = *(int *)(iVar10 + 0x28);
          iVar9 = **(int **)(iVar11 + DAT_00078e60);
          GRP_SetAlpha(*(undefined4 *)(iVar10 + 0x44));
          GRP_DrawSubImageEX(iVar12 - iVar8,iVar4 - iVar9,iVar3,uVar7,
                             *(undefined4 *)(iVar6 + iVar5 * 4),iVar3 * extraout_r1,0,4,uVar2,cVar1)
          ;
        }
      }
      iVar10 = iVar10 + 0x28;
    }
  }
  return;
}

