// drawKill @ 0006b11c

void drawKill(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  pcVar3 = *(char **)(DAT_0006b190 + 0x6b12a);
  iVar2 = 0;
  iVar4 = **(int **)(DAT_0006b18c + 0x6b128);
  cVar1 = *pcVar3;
  if ((cVar1 < '\n') && ('\a' < cVar1)) {
    GRP_SetScale(10);
    iVar2 = -10;
  }
  if ('\0' < *pcVar3) {
    drawImageNumber((int)**(short **)(DAT_0006b194 + 0x6b15a),iVar4 + -0x28,iVar2 + 0xf,2,0,0,6,0);
    GRP_DrawImage(*(undefined4 *)(*(int *)(DAT_0006b198 + 0x6b17c) + 0xc),iVar4 + -0x1e,10,0,0);
  }
  return;
}

