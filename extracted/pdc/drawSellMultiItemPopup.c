// drawSellMultiItemPopup @ 000385dc

void drawSellMultiItemPopup(void)

{
  int iVar1;
  char *__format;
  int iVar2;
  char *__dest;
  undefined4 *puVar3;
  int iVar4;
  short *psVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = DAT_00038804 + 0x385e8;
  piVar6 = *(int **)(iVar8 + DAT_00038808);
  iVar1 = *piVar6;
  iVar2 = **(int **)(iVar8 + DAT_0003880c);
  drawOkPopupBox(iVar1 + -0x78,iVar2 + -0x5a);
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar8 + DAT_00038810) + 0x44),iVar1 + 0x5f,iVar2 + -0x52,0,
                1);
  GRP_SetColor(DAT_00038814);
  __dest = *(char **)(iVar8 + DAT_00038818);
  puVar3 = *(undefined4 **)(iVar8 + DAT_0003881c);
  strcpy(__dest,(char *)(*(short *)*puVar3 * 0x2d + *(int *)(iVar8 + DAT_00038820)));
  GL_DrawString(__dest,iVar1,iVar2 + -0x53,1);
  iVar7 = *(int *)(iVar8 + DAT_00038824);
  GRP_DrawImage(*(undefined4 *)(iVar7 + 0x8c),*piVar6,iVar2 + -0x3e,1,0);
  iVar4 = *(int *)(iVar8 + DAT_0003882c) + *(short *)*puVar3 * 9;
  GRP_DrawSubImage(*piVar6,iVar2 + -0x3c,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar4 + 8) * 4 + *(int *)(iVar8 + DAT_00038828)),
                   *(char *)(iVar4 + 3) * 0x12,0,1,0);
  GRP_SetColor(DAT_00038814);
  GL_DrawString(*(undefined4 *)(iVar8 + DAT_00038830),iVar1,iVar2 + -0x19,1);
  GRP_SetColor(0);
  GRP_FillBox(*piVar6,iVar2,0x32,0xe,1,2);
  GRP_SetColor(DAT_00038814);
  __format = (char *)(DAT_00038834 + 0x386e8);
  psVar5 = *(short **)(iVar8 + DAT_00038838);
  sprintf(__dest,__format,(int)*psVar5);
  GL_DrawString(__dest,iVar1,iVar2 + 6,4);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar6 + -0x32,iVar2,0x23,0x2e,*(undefined4 *)(iVar7 + 0x70),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar6 + 0x32,iVar2,0x23,0x2e,*(undefined4 *)(iVar7 + 0x74),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar6,iVar2 + -0xc,0x2e,0x23,*(undefined4 *)(iVar7 + 0x68),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar6,iVar2 + 0xe,0x2e,0x23,*(undefined4 *)(iVar7 + 0x6c),0,0,1,7,1);
  GRP_SetColor(DAT_0003883c);
  iVar2 = iVar2 + 0x1a;
  GRP_FillBox(*piVar6,iVar2,0x8c,0xe,1,2);
  GRP_SetColor(DAT_00038840);
  GL_DrawString(DAT_00038844 + 0x387d0,iVar1 + -0x3c,iVar2,0);
  GRP_SetColor(DAT_00038848);
  iVar4 = getItemSellPrice(*puVar3);
  sprintf(__dest,__format,iVar4 * *psVar5);
  GL_DrawString(__dest,iVar1 + 0x3c,iVar2,2);
  return;
}

