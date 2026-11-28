// drawDropItem @ 0005eb48

void drawDropItem(int param_1)

{
  short sVar1;
  char *param3;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  short *local_34;
  int local_30;
  int local_28;
  
  iVar9 = DAT_0005ed8c + 0x5eb54;
  psVar7 = *(short **)(iVar9 + DAT_0005ed90);
  local_30 = 0;
  local_28 = 0;
  psVar8 = psVar7;
  do {
    iVar3 = (int)*psVar8;
    if ((iVar3 != -1) &&
       ((0x13 < *(int *)((int)psVar7 + local_30 + 0x18) ||
        (**(int **)(iVar9 + DAT_0005ed94) << 0x1f < 0)))) {
      sVar1 = psVar8[8];
      iVar4 = *(int *)((int)psVar7 + local_30 + 0xc);
      iVar10 = *(int *)(psVar8 + 2) - (int)*(short *)(*(int *)(iVar9 + DAT_0005ed9c) + DAT_0005ed98)
      ;
      iVar5 = *(int *)((int)psVar7 + local_30 + 8) -
              (int)*(short *)(*(int *)(iVar9 + DAT_0005ed9c) + DAT_0005eda0);
      puVar6 = *(undefined4 **)(iVar9 + DAT_0005eda4);
      if (iVar3 == -2) {
        param3 = (char *)getLocalizedString(DAT_0005eda8 + 0x5ebb2);
        local_34 = *(short **)(iVar9 + DAT_0005edac);
        sprintf((char *)local_34,(char *)(DAT_0005edb0 + 0x5ebc0),iVar4,param3);
        iVar3 = getImageStringLength(local_34);
        GRP_DrawImage(*puVar6,iVar10,iVar5 + -2,4,0);
        GRP_DrawSubImage(iVar10 + -8,iVar5 + -0xf,0x10,0xf,
                         *(undefined4 *)(*(int *)(iVar9 + DAT_0005edb4) + 0xe4),0,0,0,0);
        iVar4 = withinRange((int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),
                            *(undefined4 *)(psVar8 + 2),*(undefined4 *)((int)psVar7 + local_30 + 8))
        ;
        if (iVar4 < 0x385) {
          GRP_SetColor(0);
          GRP_SetAlpha(100);
          GRP_FillBox(iVar10 + (-2 - (iVar3 >> 1)),iVar5,iVar3 + 4,0x10,0,0);
          uVar2 = DAT_0005edb8;
LAB_0005ed32:
          GRP_SetColor(uVar2);
          GL_DrawString(local_34,iVar10,iVar5 + 2,1);
        }
      }
      else {
        local_34 = psVar7 + local_28 * 0x2a + 0x11;
        iVar4 = getImageStringLength(local_34);
        GRP_DrawImage(*puVar6,iVar10,iVar5 + -2,4,0);
        if (iVar3 == DAT_0005edbc) {
          GRP_DrawImage(*(undefined4 *)(*(int *)(iVar9 + DAT_0005edb4) + 0x114),iVar10,iVar5,4,0);
        }
        else {
          iVar3 = *(int *)(iVar9 + DAT_0005edc4) + iVar3 * 9;
          GRP_DrawSubImage(iVar10 + -9,iVar5 + -0x12,0x12,0x12,
                           *(undefined4 *)
                            (*(char *)(iVar3 + 8) * 4 + *(int *)(iVar9 + DAT_0005edc0)),
                           *(char *)(iVar3 + 3) * 0x12,0,0,0);
        }
        iVar3 = withinRange((int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),
                            *(undefined4 *)(psVar8 + 2),*(undefined4 *)((int)psVar7 + local_30 + 8))
        ;
        if (iVar3 < 0x385) {
          GRP_SetColor(0);
          GRP_SetAlpha(100);
          GRP_FillBox((iVar10 - (iVar4 >> 1)) + -2,iVar5,iVar4 + 4,0x10,0,0);
          uVar2 = getItemStrColor((int)(char)sVar1);
          goto LAB_0005ed32;
        }
      }
      iVar3 = *(int *)((int)psVar7 + local_30 + 0x14);
      iVar4 = iVar3 + -1;
      *(int *)((int)psVar7 + local_30 + 0x14) = iVar4;
      if (iVar4 < 0) {
        *(undefined4 *)((int)psVar7 + local_30 + 0x14) = 0x19;
      }
      else if (iVar4 < 3) {
        GRP_DrawImage(*(undefined4 *)((10 - iVar3) * 4 + *(int *)(iVar9 + DAT_0005edb4)),iVar10,
                      iVar5,4,1);
      }
    }
    psVar8 = psVar8 + 0x2a;
    local_28 = local_28 + 1;
    local_30 = local_30 + 0x54;
    if (local_30 == DAT_0005edc8) {
      return;
    }
  } while( true );
}

