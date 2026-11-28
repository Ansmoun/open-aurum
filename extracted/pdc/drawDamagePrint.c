// drawDamagePrint @ 000567c8

/* WARNING: Function: __gnu_thumb1_case_uhi replaced with injection: switch16_uhi_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0005680e) */
/* WARNING: Removing unreachable block (ram,0x0005680e) */

void drawDamagePrint(void)

{
  char cVar1;
  byte bVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  char *pcVar11;
  short sVar12;
  int iVar13;
  short sVar14;
  char *pcVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  int local_34;
  
  iVar4 = DAT_00056a68 + 0x567d4;
  pcVar15 = *(char **)(iVar4 + DAT_00056a6c);
  pcVar7 = pcVar15 + 0xf0;
  pcVar11 = pcVar15 + 8;
  do {
    if (*pcVar15 < '\0') goto switchD_0005680e_caseD_3;
    sVar14 = *(short *)(pcVar15 + 2) - *(short *)(*(int *)(iVar4 + DAT_00056a70) + DAT_00056a74);
    sVar12 = *(short *)(pcVar15 + 4) - *(short *)(*(int *)(iVar4 + DAT_00056a70) + DAT_00056a78);
    switch(*pcVar15) {
    case '\0':
      cVar1 = pcVar15[6];
      uVar3 = 5;
      if ((((cVar1 != '\b') && (uVar3 = 0xf, cVar1 != '\a')) && (uVar3 = 10, cVar1 != '\x06')) &&
         ((uVar3 = 8, cVar1 != '\x05' && (uVar3 = 0, cVar1 == '\x04')))) {
        uVar3 = 5;
      }
      GRP_SetScale(uVar3);
      if (pcVar15[6] < '\x03') {
        *(short *)(pcVar15 + 4) = *(short *)(pcVar15 + 4) + -6;
        iVar5 = (pcVar15[6] + 1) * 0x28;
LAB_0005693a:
        GRP_SetAlpha(iVar5);
      }
      else if (pcVar15[6] < '\x05') {
        iVar5 = 200;
        goto LAB_0005693a;
      }
      uVar3 = *(undefined4 *)pcVar11;
      uVar16 = 0;
      goto LAB_00056858;
    case '\x01':
      uVar3 = 0xff0000;
      break;
    case '\x02':
      iVar5 = *(int *)(iVar4 + DAT_00056a84);
      if (pcVar15[6] < 3) {
        GRP_SetAlpha(pcVar15[6] * 0x32 + 0x37);
      }
      uVar16 = *(undefined4 *)(iVar5 + 0x10);
      uVar17 = 0x2f;
      goto LAB_000569ce;
    default:
      goto switchD_0005680e_caseD_3;
    case '\x04':
      iVar5 = *(int *)(iVar4 + DAT_00056a84);
      if (pcVar15[6] < 3) {
        GRP_SetAlpha(pcVar15[6] * 0x32 + 0x37);
      }
      uVar16 = *(undefined4 *)(iVar5 + 0x10);
      uVar17 = 0;
LAB_000569ce:
      uVar18 = 0;
      local_34 = (int)sVar14;
      iVar6 = (int)sVar12;
      uVar3 = 0x2f;
      uVar10 = 0x15;
LAB_00056b3e:
      GRP_DrawSubImage(local_34,iVar6,uVar3,uVar10,uVar16,uVar17,0,uVar18,0);
      goto switchD_0005680e_caseD_3;
    case '\x05':
      uVar3 = 0xff00;
      break;
    case '\x06':
      uVar3 = 0xff;
      break;
    case '\a':
      iVar5 = *(int *)(iVar4 + DAT_00056a84);
      if (pcVar15[6] < 3) {
        GRP_SetAlpha(pcVar15[6] * 0x32 + 0x37);
      }
      GRP_DrawImage(*(undefined4 *)(iVar5 + 0x14),(int)sVar14,(int)sVar12,0,0);
      goto switchD_0005680e_caseD_3;
    case '\b':
      iVar5 = (int)pcVar15[6];
      if (pcVar15[6] == '\a') {
        local_34 = 1;
LAB_00056a3e:
        GRP_SetAlpha(200);
      }
      else {
        if (iVar5 == 6) {
          local_34 = 2;
          goto LAB_00056a3e;
        }
        if (iVar5 == 5) {
          local_34 = 3;
          goto LAB_00056a3e;
        }
        if (iVar5 == 4) {
          local_34 = 4;
          goto LAB_00056a3e;
        }
        if (3 < iVar5) {
          local_34 = 5;
          goto LAB_00056a3e;
        }
        GRP_SetAlpha(iVar5 * 0x32);
        local_34 = 5;
      }
      GRP_DrawImageEX(*(undefined4 *)(local_34 * 4 + *(int *)(iVar4 + DAT_00056a90)),(int)sVar14,
                      (int)sVar12,4,7,1);
      goto switchD_0005680e_caseD_3;
    case '\t':
      bVar2 = pcVar15[6];
      if (((char)bVar2 < 5) && ((int)((uint)bVar2 << 0x1f) < 0)) goto switchD_0005680e_caseD_3;
      iVar9 = 10 - (char)bVar2;
      iVar8 = (int)sVar14 + iVar9 * -2;
      iVar5 = (int)sVar12 + iVar9 * -2;
      iVar13 = *(int *)(iVar4 + DAT_00056b64);
      GRP_DrawSubImage(iVar8,iVar5,0xc,0xc,*(undefined4 *)(iVar13 + 0x38),0,0,4,0);
      iVar6 = (int)sVar12 + iVar9 * 2;
      GRP_DrawSubImage(iVar8,iVar6,0xc,0xc,*(undefined4 *)(iVar13 + 0x38),0xc,0,4,0);
      local_34 = (int)sVar14 + iVar9 * 2;
      GRP_DrawSubImage(local_34,iVar5,0xd,0xc,*(undefined4 *)(iVar13 + 0x38),0x18,0,4,0);
      uVar16 = *(undefined4 *)(iVar13 + 0x38);
      uVar17 = 0x25;
      uVar18 = 4;
      uVar3 = 10;
      uVar10 = 0xc;
      goto LAB_00056b3e;
    case '\n':
      uVar3 = DAT_00056a7c;
      break;
    case '\v':
      uVar3 = DAT_00056a80;
      break;
    case '\f':
      uVar3 = DAT_00056a88;
      break;
    case '\r':
      uVar3 = DAT_00056a8c;
      break;
    case '\x0e':
      GRP_SetColor(DAT_00056a7c);
      uVar3 = *(undefined4 *)pcVar11;
      goto LAB_000568b8;
    case '\x0f':
      GRP_SetColor(DAT_00056a80);
      uVar3 = *(undefined4 *)pcVar11;
LAB_000568b8:
      drawImageNumber(uVar3,sVar14 + -0xf,(int)sVar12,3,4,0,3,0);
      GRP_DrawSubImageEX(sVar14 + -0x1e,(int)sVar12,0xb,0xb,**(undefined4 **)(iVar4 + DAT_00056a84),
                         0x8b,0,3,4,0);
      goto switchD_0005680e_caseD_3;
    }
    GRP_SetColor(uVar3);
    uVar3 = *(undefined4 *)pcVar11;
    uVar16 = 4;
LAB_00056858:
    drawImageNumber(uVar3,(int)sVar14,(int)sVar12,4,uVar16,0,3,0);
switchD_0005680e_caseD_3:
    pcVar15 = pcVar15 + 0xc;
    pcVar11 = pcVar11 + 0xc;
    if (pcVar15 == pcVar7) {
      return;
    }
  } while( true );
}

