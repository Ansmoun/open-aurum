// drawHeroInfo @ 0004b07c

void drawHeroInfo(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int *piVar12;
  int *piVar13;
  char *pcVar14;
  int iVar15;
  int local_24;
  
  iVar11 = DAT_0004b3f8 + 0x4b088;
  iVar15 = **(int **)(iVar11 + DAT_0004b3fc);
  cVar1 = **(char **)(iVar11 + DAT_0004b400);
  if ((cVar1 == '\x01') || (cVar1 == '\0')) {
    local_24 = 0x5f;
    iVar3 = 0x38;
  }
  else {
    iVar3 = 0;
    local_24 = 0;
  }
  pcVar6 = *(char **)(iVar11 + DAT_0004b404);
  cVar2 = *pcVar6;
  if (cVar2 == '\x01') {
    iVar7 = *(int *)(iVar11 + DAT_0004b408);
    piVar12 = *(int **)(iVar11 + DAT_0004b410);
    piVar13 = *(int **)(iVar11 + DAT_0004b414);
    if (cVar1 == '\0') {
      GRP_SetColor(DAT_0004b40c);
      GL_DrawString(iVar7 + *pcVar6 * 0x10,*piVar12,*piVar13 + -0x2a,1);
      GRP_SetColor(DAT_0004b418);
      iVar4 = *piVar12;
      iVar7 = DAT_0004b43c + 0x4b28c;
      iVar8 = *piVar13 + -0x1d;
    }
    else {
      GRP_SetColor(DAT_0004b40c);
      GL_DrawString(iVar7 + *pcVar6 * 0x10,*piVar12,*piVar13 + 0x2c,1);
      GRP_SetColor(DAT_0004b418);
      iVar4 = *piVar12;
      iVar7 = DAT_0004b440 + 0x4b2bc;
      iVar8 = *piVar13 + 0x39;
    }
    GL_DrawString(iVar7,iVar4 + 0x6f,iVar8,2);
    GRP_SetColor(DAT_0004b424);
    iVar4 = param_2 + 5;
    iVar8 = 0;
    iVar7 = iVar4;
    do {
      iVar10 = iVar8 * 0x10;
      if ((char)iVar8 < '\x03') {
        iVar5 = param_1 + 3;
        iVar9 = iVar7;
      }
      else {
        iVar9 = iVar7 + -0x3f;
        iVar5 = param_1 + 3 + local_24;
      }
      iVar8 = iVar8 + 1;
      GL_DrawString(*(int *)(iVar11 + DAT_0004b444) + iVar10,iVar5,iVar9,0);
      iVar7 = iVar7 + 0x15;
    } while (iVar8 != 6);
    GRP_SetColor(DAT_0004b42c);
    pcVar6 = *(char **)(iVar11 + DAT_0004b430);
    pcVar14 = (char *)(DAT_0004b448 + 0x4b31c);
    sprintf(pcVar6,pcVar14,(int)**(short **)(iVar11 + DAT_0004b44c));
    iVar3 = param_1 + iVar3 + 0x18;
    GL_DrawString(pcVar6,iVar3,iVar4,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x66));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x2f,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 100));
    iVar3 = iVar3 + local_24;
    GL_DrawString(pcVar6,iVar3,iVar4,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x68));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x1a,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x6a));
  }
  else if (cVar2 == '\x02') {
    iVar7 = *(int *)(iVar11 + DAT_0004b408);
    piVar12 = *(int **)(iVar11 + DAT_0004b410);
    piVar13 = *(int **)(iVar11 + DAT_0004b414);
    if (cVar1 == '\0') {
      GRP_SetColor(DAT_0004b40c);
      GL_DrawString(iVar7 + *pcVar6 * 0x10,*piVar12 + 0x46,*piVar13 + -0x2a,1);
      GRP_SetColor(DAT_0004b418);
      iVar4 = *piVar12;
      iVar7 = DAT_0004b450 + 0x4b3f2;
      iVar8 = *piVar13 + -0x1d;
    }
    else {
      GRP_SetColor(DAT_0004b40c);
      GL_DrawString(iVar7 + *pcVar6 * 0x10,*piVar12 + 0x46,*piVar13 + 0x2c,1);
      GRP_SetColor(DAT_0004b59c);
      iVar4 = *piVar12;
      iVar7 = DAT_0004b5a0 + 0x4b482;
      iVar8 = *piVar13 + 0x39;
    }
    GL_DrawString(iVar7,iVar4 + 0x6f,iVar8,2);
    GRP_SetColor(DAT_0004b5a4);
    iVar4 = param_2 + 5;
    iVar8 = 0;
    iVar7 = iVar4;
    do {
      iVar10 = iVar8 * 0x10;
      if ((char)iVar8 < '\x03') {
        iVar5 = param_1 + 3;
        iVar9 = iVar7;
      }
      else {
        iVar9 = iVar7 + -0x3f;
        iVar5 = param_1 + 3 + local_24;
      }
      iVar8 = iVar8 + 1;
      GL_DrawString(*(int *)(iVar11 + DAT_0004b5a8) + iVar10,iVar5,iVar9,0);
      iVar7 = iVar7 + 0x15;
    } while (iVar8 != 6);
    GRP_SetColor(DAT_0004b5ac);
    pcVar6 = *(char **)(iVar11 + DAT_0004b5b0);
    pcVar14 = (char *)(DAT_0004b5b4 + 0x4b4e2);
    sprintf(pcVar6,pcVar14,(int)**(short **)(iVar11 + DAT_0004b5b8));
    iVar3 = param_1 + iVar3 + 0x18;
    GL_DrawString(pcVar6,iVar3,iVar4,2);
    sprintf(pcVar6,pcVar14,(int)**(short **)(iVar11 + DAT_0004b5bc));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x1a,2);
    sprintf(pcVar6,pcVar14,(int)*(char *)(iVar15 + 0x2c));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x2f,2);
    sprintf(pcVar6,pcVar14,(int)*(char *)(iVar15 + 0x2d));
    iVar3 = iVar3 + local_24;
    GL_DrawString(pcVar6,iVar3,iVar4,2);
    sprintf(pcVar6,pcVar14,(int)**(short **)(iVar11 + DAT_0004b5c0));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x1a,2);
    sprintf(pcVar6,pcVar14,(int)**(short **)(iVar11 + DAT_0004b5c4));
  }
  else {
    if (cVar2 != '\0') {
      return;
    }
    iVar7 = *(int *)(iVar11 + DAT_0004b408);
    piVar12 = *(int **)(iVar11 + DAT_0004b410);
    piVar13 = *(int **)(iVar11 + DAT_0004b414);
    if (cVar1 == '\0') {
      GRP_SetColor(DAT_0004b40c);
      GL_DrawString(iVar7 + *pcVar6 * 0x10,*piVar12 + -0x46,*piVar13 + -0x2a,1);
      GRP_SetColor(DAT_0004b418);
      iVar4 = *piVar12;
      iVar7 = DAT_0004b41c + 0x4b10c;
      iVar8 = *piVar13 + -0x1d;
    }
    else {
      GRP_SetColor(DAT_0004b40c);
      GL_DrawString(iVar7 + *pcVar6 * 0x10,*piVar12 + -0x46,*piVar13 + 0x2c,1);
      GRP_SetColor(DAT_0004b418);
      iVar4 = *piVar12;
      iVar7 = DAT_0004b420 + 0x4b13e;
      iVar8 = *piVar13 + 0x39;
    }
    GL_DrawString(iVar7,iVar4 + 0x6f,iVar8,2);
    GRP_SetColor(DAT_0004b424);
    iVar4 = param_2 + 5;
    iVar8 = 0;
    iVar7 = iVar4;
    do {
      iVar10 = iVar8 * 0x10;
      if ((char)iVar8 < '\x03') {
        iVar5 = param_1 + 3;
        iVar9 = iVar7;
      }
      else {
        iVar9 = iVar7 + -0x3f;
        iVar5 = param_1 + 3 + local_24;
      }
      iVar8 = iVar8 + 1;
      GL_DrawString(*(int *)(iVar11 + DAT_0004b428) + iVar10,iVar5,iVar9,0);
      iVar7 = iVar7 + 0x15;
    } while (iVar8 != 6);
    GRP_SetColor(DAT_0004b42c);
    pcVar6 = *(char **)(iVar11 + DAT_0004b430);
    sprintf(pcVar6,(char *)(DAT_0004b434 + 0x4b19e),*(int *)(iVar15 + 0x34),*(int *)(iVar15 + 0x38))
    ;
    iVar11 = DAT_0004b438;
    iVar3 = param_1 + iVar3 + 0x18;
    GL_DrawString(pcVar6,iVar3,iVar4,2);
    pcVar14 = (char *)(iVar11 + 0x4b1c0);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x70));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x1a,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x78));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x2f,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x7c));
    iVar3 = iVar3 + local_24;
    GL_DrawString(pcVar6,iVar3,iVar4,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x7e));
    GL_DrawString(pcVar6,iVar3,param_2 + 0x1a,2);
    sprintf(pcVar6,pcVar14,(int)*(short *)(iVar15 + 0x80));
  }
  GL_DrawString(pcVar6,iVar3,param_2 + 0x2f,2);
  return;
}

