// drawDeleteMultiItemPopup @ 00038ad8

void drawDeleteMultiItemPopup(void)

{
  int iVar1;
  int iVar2;
  char *__dest;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  
  iVar7 = DAT_00038c98 + 0x38ae4;
  piVar5 = *(int **)(iVar7 + DAT_00038c9c);
  iVar1 = *piVar5;
  iVar2 = **(int **)(iVar7 + DAT_00038ca0);
  drawOkPopupBox(iVar1 + -0x78,iVar2 + -0x5a);
  GRP_DrawImage(*(undefined4 *)(*(int *)(iVar7 + DAT_00038ca4) + 0x44),iVar1 + 0x5f,iVar2 + -0x52,0,
                1);
  GRP_SetColor(DAT_00038ca8);
  __dest = *(char **)(iVar7 + DAT_00038cac);
  puVar3 = *(undefined4 **)(iVar7 + DAT_00038cb0);
  strcpy(__dest,(char *)(*(short *)*puVar3 * 0x2d + *(int *)(iVar7 + DAT_00038cb4)));
  GL_DrawString(__dest,iVar1,iVar2 + -0x53,1);
  iVar6 = *(int *)(iVar7 + DAT_00038cb8);
  GRP_DrawImage(*(undefined4 *)(iVar6 + 0x8c),*piVar5,iVar2 + -0x41,1,0);
  iVar4 = *(int *)(iVar7 + DAT_00038cbc) + *(short *)*puVar3 * 9;
  GRP_DrawSubImage(*piVar5,iVar2 + -0x3c,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar4 + 8) * 4 + *(int *)(iVar7 + DAT_00038cc0)),
                   *(char *)(iVar4 + 3) * 0x12,0,1,0);
  GRP_SetColor(DAT_00038ca8);
  GL_DrawString(*(undefined4 *)(iVar7 + DAT_00038cc4),iVar1,iVar2 + -0x19,1);
  GRP_SetColor(0);
  GRP_FillBox(*piVar5,iVar2,0x32,0xe,1,2);
  GRP_SetColor(DAT_00038ca8);
  sprintf(__dest,(char *)(DAT_00038ccc + 0x38be2),(int)**(short **)(iVar7 + DAT_00038cc8));
  GL_DrawString(__dest,iVar1,iVar2 + 6,4);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar5 + -0x32,iVar2,0x23,0x2e,*(undefined4 *)(iVar6 + 0x70),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar5 + 0x32,iVar2,0x23,0x2e,*(undefined4 *)(iVar6 + 0x74),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar5,iVar2 + -0xc,0x2e,0x23,*(undefined4 *)(iVar6 + 0x68),0,0,1,7,1);
  GRP_SetScale(0xfffffff9);
  GRP_DrawSubImageEX(*piVar5,iVar2 + 0xe,0x2e,0x23,*(undefined4 *)(iVar6 + 0x6c),0,0,1,7,1);
  return;
}

