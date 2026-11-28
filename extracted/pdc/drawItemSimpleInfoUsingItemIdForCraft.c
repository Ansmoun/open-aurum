// drawItemSimpleInfoUsingItemIdForCraft @ 0003f5bc

void drawItemSimpleInfoUsingItemIdForCraft(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *__dest;
  int iVar2;
  char *__src;
  int iVar3;
  int iVar4;
  undefined4 local_24;
  
  iVar1 = DAT_0003f668 + 0x3f5ca;
  iVar3 = *(int *)(iVar1 + DAT_0003f66c);
  iVar2 = iVar3 + param_1 * 9;
  local_24 = getItemStrColor((int)*(char *)(iVar2 + 1));
  if (*(char *)(iVar2 + 1) == '\0') {
    local_24 = DAT_0003f670;
  }
  iVar4 = **(int **)(iVar1 + DAT_0003f674);
  __src = (char *)(param_1 * 0x2d + *(int *)(iVar1 + DAT_0003f678));
  iVar2 = getImageStringLength(__src);
  iVar4 = iVar4 - (iVar2 + 0x1e) / 2;
  iVar3 = iVar3 + param_1 * 9;
  GRP_DrawSubImage(iVar4,param_3 + 3,0x12,0x12,
                   *(undefined4 *)(*(char *)(iVar3 + 8) * 4 + *(int *)(iVar1 + DAT_0003f67c)),
                   *(char *)(iVar3 + 3) * 0x12,0,0,0);
  GRP_SetColor(local_24);
  __dest = *(char **)(iVar1 + DAT_0003f680);
  strcpy(__dest,__src);
  GL_DrawString(__dest,iVar4 + 0x1e,param_3 + 5,0);
  return;
}

