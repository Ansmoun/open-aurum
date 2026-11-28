// drawDialog @ 0005ac54

void drawDialog(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  undefined2 uVar10;
  int *piVar11;
  int iVar12;
  undefined4 *puVar13;
  int *piVar14;
  int iVar15;
  int *piVar16;
  int iVar17;
  int local_2c;
  
  iVar15 = DAT_0005af1c + 0x5ac60;
  if (0 < **(int **)(iVar15 + DAT_0005af20)) {
    return;
  }
  piVar16 = *(int **)(iVar15 + DAT_0005af24);
  piVar14 = *(int **)(iVar15 + DAT_0005af2c);
  iVar7 = *(int *)(iVar15 + DAT_0005af30);
  iVar17 = *(int *)(iVar15 + DAT_0005af34);
  if (**(char **)(iVar15 + DAT_0005af28) == '\0') {
    if (**(char **)(iVar15 + DAT_0005af38) == '\0') {
      iVar6 = *piVar14;
      iVar8 = iVar6 * 2;
      uVar2 = *(ushort *)(iVar7 + iVar8);
      if (DAT_0005af64 < uVar2) goto LAB_0005af06;
      if ((short)uVar2 < 0xf) {
        cVar1 = **(char **)(iVar15 + DAT_0005af68);
        if (cVar1 == '\x01') {
          uVar10 = 5;
        }
        else if (cVar1 == '\x02') {
          uVar10 = 10;
        }
        else {
          if (cVar1 != '\0') goto LAB_0005ada6;
          uVar10 = 0;
        }
        *(undefined2 *)(iVar7 + iVar8) = uVar10;
      }
LAB_0005ada6:
      local_2c = 0;
      if (0xb < *(short *)(iVar7 + iVar6 * 2)) {
        local_2c = *piVar16;
        if (**(int **)(iVar15 + DAT_0005af6c) != 0) {
          iVar6 = MC_grpGetImageProperty(**(int **)(iVar15 + DAT_0005af6c),0);
          local_2c = local_2c - iVar6;
        }
      }
      piVar9 = *(int **)(iVar15 + DAT_0005af3c);
      if (**(byte **)(iVar15 + DAT_0005af70) < 0x80) {
        piVar11 = *(int **)(iVar15 + DAT_0005af6c);
        if (*piVar11 != 0) {
          iVar6 = MC_grpGetImageProperty(*piVar11,1);
          if (local_2c != 0) {
            iVar6 = iVar6 + 100;
          }
          if (**(char **)(iVar15 + DAT_0005af74) == '\x03') {
            GRP_DrawImageEX(*piVar11,local_2c,*piVar9 - iVar6,0,3,0);
          }
          else {
            GRP_DrawImage(*piVar11,local_2c,*piVar9 - iVar6,0,0);
          }
        }
      }
      drawGameUIDialogueBox(**(undefined4 **)(iVar15 + DAT_0005af50),*piVar9,*piVar16,100,7,0xe,1);
      iVar6 = MC_grpGetImageProperty(*(undefined4 *)(iVar17 + 0x68),0);
      iVar8 = MC_grpGetImageProperty(*(undefined4 *)(iVar17 + 0x68),1);
      if (local_2c != 0) {
        local_2c = *piVar16 - iVar6;
      }
      iVar12 = (*piVar9 + -100) - iVar8;
      GRP_DrawImage(*(undefined4 *)(iVar17 + 0x68),local_2c,iVar12,0,1);
      GRP_SetColor(DAT_0005af78);
      GL_SetFontType(2);
      GL_DrawString(*(short *)(iVar7 + *piVar14 * 2) * 0x39 + *(int *)(iVar15 + DAT_0005af7c),
                    local_2c + (iVar6 >> 1),iVar12 + (iVar8 >> 1),4);
      uVar5 = DAT_0005af80;
      puVar13 = *(undefined4 **)(iVar15 + DAT_0005af48);
      *puVar13 = *(undefined4 *)(*piVar14 * 4 + *(int *)(iVar15 + DAT_0005af44));
      GRP_SetColor(uVar5);
      drawTextImage(*puVar13,**(undefined4 **)(iVar15 + DAT_0005af84),
                    **(int **)(iVar15 + DAT_0005af88) + -6,**(undefined4 **)(iVar15 + DAT_0005af4c),
                    0x2d);
      GL_SetFontType(1);
      goto LAB_0005af06;
    }
  }
  else {
    GRP_SetColor(0);
    GRP_FillBox(0,0,*piVar16,**(undefined4 **)(iVar15 + DAT_0005af3c),0,0);
  }
  GRP_SetColor(DAT_0005af40);
  iVar6 = *piVar14;
  uVar5 = *(undefined4 *)(iVar6 * 4 + *(int *)(iVar15 + DAT_0005af44));
  puVar13 = *(undefined4 **)(iVar15 + DAT_0005af48);
  *puVar13 = uVar5;
  sVar3 = *(short *)(iVar7 + iVar6 * 2);
  if (sVar3 == 0x6a) {
    uVar4 = drawCharString(uVar5,**(int **)(iVar15 + DAT_0005af50) -
                                 (**(int **)(iVar15 + DAT_0005af4c) >> 1),
                           **(int **)(iVar15 + DAT_0005af54) + -0x32,
                           **(int **)(iVar15 + DAT_0005af4c),0x14);
    **(undefined1 **)(iVar15 + DAT_0005af58) = uVar4;
  }
  else if ((sVar3 == 0x6e) || (sVar3 == 0x6b)) {
    GL_SetFontType(3);
    piVar14 = *(int **)(iVar15 + DAT_0005af54);
    drawTextImage(*puVar13,**(int **)(iVar15 + DAT_0005af50) + -0x6e,*piVar14 + -0x19,0xdc,0x1e);
    GL_SetFontType(1);
    iVar7 = (int)**(char **)(iVar15 + DAT_0005af5c);
    if (iVar7 < 0x24) {
      if (4 < iVar7) goto LAB_0005ad5a;
      iVar7 = 5 - iVar7;
    }
    else {
      iVar7 = iVar7 + -0x23;
    }
    GRP_SetBufOPLevel(iVar7);
    GRP_BufferEffect(0,*piVar14 + -10,*piVar16,0x28,5,**(undefined4 **)(iVar15 + DAT_0005af60));
  }
LAB_0005ad5a:
  GRP_DrawImage(*(undefined4 *)(iVar17 + 0x78),*piVar16 + -0x3c,2,0,0);
LAB_0005af06:
  GRP_DrawImage(*(undefined4 *)(iVar17 + 0x78),*piVar16 + -0x3c,2,0,0);
  return;
}

