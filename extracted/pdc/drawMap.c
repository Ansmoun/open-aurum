// drawMap @ 00033b3c

void drawMap(int param_1)

{
  int *piVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  int iVar9;
  int *piVar10;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_24;
  
  piVar1 = (int *)getScreenEffect();
  pcVar2 = (char *)GRP_GetBufferEffect();
  iVar9 = DAT_00033e0c + 0x33b56;
  piVar5 = *(int **)(iVar9 + DAT_00033e10);
  piVar10 = *(int **)(iVar9 + DAT_00033e18);
  if (*(char *)(param_1 + DAT_00033e14) != '\0') {
    GRP_SetColor(0);
    GRP_FillBox(0,0,*piVar5,*piVar10,0,0);
  }
  iVar7 = DAT_00033e20;
  iVar6 = (int)*(short *)(param_1 + DAT_00033e1c);
  **(int **)(iVar9 + DAT_00033e24) = iVar6;
  iVar7 = (int)*(short *)(param_1 + iVar7);
  **(int **)(iVar9 + DAT_00033e28) = iVar7;
  if (iVar6 < 0) {
    local_34 = -iVar6;
    local_3c = iVar6 + *piVar5;
    iVar6 = 0;
  }
  else {
    local_3c = *piVar5;
    local_34 = 0;
    if ((int)*(short *)(param_1 + DAT_00033e2c) < iVar6 + local_3c) {
      local_3c = local_3c + ((int)*(short *)(param_1 + DAT_00033e2c) - (iVar6 + local_3c));
    }
  }
  if (iVar7 < 0) {
    local_24 = -iVar7;
    iVar3 = *piVar10 + iVar7;
    local_40 = 0;
  }
  else {
    iVar3 = *piVar10;
    if ((int)*(short *)(param_1 + DAT_00033e30) < iVar7 + iVar3) {
      iVar3 = iVar3 + ((int)*(short *)(param_1 + DAT_00033e30) - (iVar7 + iVar3));
    }
    local_24 = 0;
    local_40 = iVar7;
  }
  if ((int)*(short *)(param_1 + DAT_00033e30) < *piVar10) {
    local_24 = 0;
    iVar3 = *piVar10;
    local_40 = iVar7;
  }
  GL_DrawSubImage(local_34,local_24,local_3c,iVar3,**(undefined4 **)(iVar9 + DAT_00033e34),iVar6,
                  local_40,0,0);
  puVar8 = *(undefined4 **)(iVar9 + DAT_00033e38);
  drawDropItem(*puVar8);
  updateAllParticleObject();
  drawBackAllEffect();
  **(undefined4 **)(iVar9 + DAT_00033e3c) = 0;
  **(undefined4 **)(iVar9 + DAT_00033e40) = 0;
  local_24 = *(int *)(param_1 + DAT_00033e44);
  local_3c = *(int *)(param_1 + DAT_00033e48);
  while( true ) {
    if (*(int *)(param_1 + DAT_00033e64) < local_3c) break;
    local_38 = 0;
    iVar7 = *(int *)(param_1 + DAT_00033e4c);
    for (local_40 = iVar7; local_40 <= *(int *)(param_1 + 0x5180); local_40 = local_40 + 1) {
      pcVar4 = (char *)(param_1 + local_3c + iVar7 * 0x33 + local_38 + DAT_00033e50);
      iVar6 = (int)*pcVar4;
      if ((iVar6 != 0x7f) && (iVar6 != -1)) {
        iVar3 = *(int *)(iVar9 + DAT_00033e54);
        iVar6 = iVar6 * 0x1e0 + iVar3;
        drawUnit(iVar6,(int)*(short *)(iVar6 + 0x92) - (int)*(short *)(param_1 + DAT_00033e1c),
                 (int)*(short *)(iVar6 + 0x94) - (int)*(short *)(param_1 + DAT_00033e20),0xffffffff)
        ;
        drawNPCName(*pcVar4 * 0x1e0 + iVar3);
      }
      local_38 = local_38 + 0x33;
    }
    if ((*piVar1 < 0) || ((char)piVar1[1] != '\0')) {
      local_38 = *(int *)(param_1 + DAT_00033e58);
      for (local_40 = *(int *)(param_1 + DAT_00033e4c); local_40 <= *(int *)(param_1 + 0x5180);
          local_40 = local_40 + 1) {
        iVar7 = (int)*(short *)(param_1 + local_3c * 2 + local_40 * 0x66 + DAT_00033e5c);
        if ((iVar7 != -1) && (iVar7 < 0x91)) {
          iVar7 = *(int *)(iVar9 + DAT_00033e60) + iVar7 * 0x10;
          if (*(int *)(iVar7 + 4) != 0) {
            drawMapObject(iVar7,local_38,local_24);
          }
        }
        local_38 = local_38 + 0x12;
      }
    }
    local_24 = local_24 + 0x12;
    local_3c = local_3c + 1;
  }
  drawAlphaUnit(*puVar8);
  if ((*piVar1 < 0) || ((char)piVar1[1] != '\0')) {
    drawObjectEffect();
  }
  drawFrontAllEffect();
  if (*pcVar2 != '\0') {
    if (-1 < *(int *)(pcVar2 + 8)) {
      GRP_SetColor();
    }
    if (-1 < *(int *)(pcVar2 + 0xc)) {
      GRP_SetAlpha();
    }
    if (-1 < *(int *)(pcVar2 + 0x10)) {
      GRP_SetBufOPLevel();
    }
    GRP_BufferEffect(*(undefined4 *)(pcVar2 + 0x14),*(undefined4 *)(pcVar2 + 0x18),
                     *(undefined4 *)(pcVar2 + 0x1c),*(undefined4 *)(pcVar2 + 0x20),
                     *(undefined4 *)(pcVar2 + 4),**(undefined4 **)(iVar9 + DAT_00033e68));
  }
  if (**(char **)(iVar9 + DAT_00033e6c) != '\0') {
    GRP_SetColor(**(undefined4 **)(iVar9 + DAT_00033e70));
    GRP_SetAlpha((int)**(short **)(iVar9 + DAT_00033e74));
    GRP_FillBox(0,0,*piVar5,*piVar10,0,0);
  }
  return;
}

