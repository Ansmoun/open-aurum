// drawRankingInfo @ 00039638

void drawRankingInfo(void)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  char *__s;
  int iVar4;
  int iVar5;
  int iVar6;
  int *local_fc;
  undefined4 local_f4 [5];
  int local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc [3];
  undefined1 auStack_c0 [24];
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined1 auStack_9c [24];
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 auStack_78 [24];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 auStack_54 [24];
  undefined1 auStack_3c [13];
  undefined1 auStack_2f [27];
  
  piVar2 = (int *)getBoxUIInfo();
  piVar3 = (int *)getButtonUIInfo();
  memset(local_cc,0,0xb4);
  uVar1 = DAT_0003989c;
  local_cc[1] = DAT_00039898;
  local_cc[0] = DAT_0003989c;
  local_cc[2] = DAT_000398a0;
  memset(auStack_c0,0,0x18);
  local_a4 = DAT_00039898;
  local_a8 = uVar1;
  local_a0 = DAT_000398a4;
  memset(auStack_9c,0,0x18);
  local_80 = DAT_00039898;
  local_84 = uVar1;
  local_7c = DAT_000398a8;
  memset(auStack_78,0,0x18);
  local_5c = DAT_00039898;
  local_60 = uVar1;
  local_58 = DAT_000398ac;
  memset(auStack_54,0,0x18);
  memcpy(auStack_3c,(void *)(DAT_000398b0 + 0x3971e),0xd);
  memset(auStack_2f,0,0x17);
  memset(local_f4,0,0x14);
  memset(&local_e0,0,0x14);
  drawGameUIWidthBox(0,0x14,0x96,0,0x11);
  GRP_SetColor(DAT_000398b4);
  GL_SetFontType(3);
  GL_DrawString(DAT_000398b8 + 0x396fa,0x4b,0x1e,4);
  GL_SetFontType(2);
  drawGameUIBox(piVar2[2],piVar2[3],*piVar2,piVar2[1],0,0);
  GRP_SetColor(DAT_000398bc);
  iVar4 = DAT_000398c4;
  GL_DrawString(DAT_000398c0 + 0x39728,piVar2[4],piVar2[3] + 0x19,4);
  iVar4 = iVar4 + 0x39732;
  local_fc = &local_e0;
  local_f4[0] = **(undefined4 **)(iVar4 + DAT_000398c8);
  local_f4[1] = **(undefined4 **)(iVar4 + DAT_000398cc);
  local_f4[2] = **(undefined4 **)(iVar4 + DAT_000398d0);
  local_f4[3] = **(undefined4 **)(iVar4 + DAT_000398d4);
  local_e0 = **(int **)(iVar4 + DAT_000398d8);
  local_dc = **(undefined4 **)(iVar4 + DAT_000398dc);
  local_d8 = **(undefined4 **)(iVar4 + DAT_000398e0);
  local_d4 = **(undefined4 **)(iVar4 + DAT_000398e4);
  local_d0 = **(undefined4 **)(iVar4 + DAT_000398e8);
  for (iVar6 = 0; iVar6 < piVar3[6]; iVar6 = iVar6 + 1) {
    GRP_SetAlpha(0x7d);
    GRP_SetColor(0);
    GRP_FillBox(piVar3[3],iVar6 * piVar3[8] + piVar3[4],*piVar3,piVar3[1],0,1);
    iVar5 = *local_fc;
    local_fc = local_fc + 1;
    GRP_DrawSubImage(piVar3[3] + 3,piVar3[4] + piVar3[2] + iVar6 * piVar3[8],0xd,0xe,
                     *(undefined4 *)(*(int *)(iVar4 + DAT_000398ec) + 100),iVar5 * 0xd,0,3,0);
    GRP_SetColor(DAT_000398f0);
    GL_DrawString(local_cc + iVar6 * 9,piVar3[3] + 0x14,piVar3[4] + piVar3[2] + iVar6 * piVar3[8],3)
    ;
    GRP_SetColor(DAT_000398f4);
    __s = *(char **)(iVar4 + DAT_000398f8);
    if (iVar6 == 4) {
      sprintf(__s,(char *)(DAT_00039900 + 0x3981c),**(undefined4 **)(iVar4 + DAT_000398fc),
              (*(undefined4 **)(iVar4 + DAT_000398fc))[1]);
    }
    else {
      sprintf(__s,(char *)(DAT_00039904 + 0x3982e),local_f4[iVar6]);
    }
    GL_DrawString(__s,piVar3[3] + *piVar3 + -5,piVar3[4] + piVar3[2] + iVar6 * piVar3[8],5);
  }
  iVar6 = piVar2[3];
  iVar5 = (*piVar2 >> 1) + piVar2[2];
  iVar4 = piVar2[1];
  drawGameUIWidthBox(iVar5,iVar6 + iVar4 + -0x1f,0xf0,1,0x10);
  GRP_SetColor(DAT_00039908);
  GL_DrawString(DAT_0003990c + 0x39888,iVar5,iVar6 + iVar4 + -0x14,4);
  drawCancelButton();
  return;
}

