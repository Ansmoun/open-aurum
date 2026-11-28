// drawChars @ 00071eb8

void drawChars(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 *puVar13;
  int iVar14;
  int local_50;
  int local_48;
  
  iVar3 = DAT_000721cc;
  iVar4 = param_5 + 1;
  iVar14 = DAT_000721d0 + 0x71ed0;
  local_48 = param_2;
  do {
    if ((param_2 + param_3 <= local_48) ||
       (uVar10 = (uint)*(byte *)(param_1 + local_48), uVar10 == 0)) {
      return;
    }
    if (uVar10 == 0x60) {
      local_48 = local_48 + 1;
      **(undefined2 **)(iVar14 + DAT_000721d8) = **(undefined2 **)(iVar14 + DAT_000721d4);
      GRP_SetColor(*(undefined4 *)
                    ((*(byte *)(param_1 + local_48) - 0x30) * 4 + *(int *)(iVar14 + DAT_000721dc)));
    }
    else if (uVar10 == 0x24) {
      **(undefined2 **)(iVar14 + DAT_000721d4) = **(undefined2 **)(iVar14 + DAT_000721d8);
    }
    else {
      if (uVar10 - 0x30 < 10) {
        uVar7 = *(undefined4 *)(*(int *)(iVar14 + DAT_000721e0) + 0x18);
        iVar11 = uVar10 * 9 + -0xb1;
LAB_00071f60:
        iVar6 = param_5 + 2;
        iVar11 = iVar11 + -0xff;
LAB_00071f62:
        uVar8 = 5;
LAB_00071f68:
        GRP_DrawFontImage(param_4,iVar6,uVar8,9,uVar7,0,iVar11);
      }
      else {
        if (uVar10 - 0x41 < 0x1a) {
          uVar7 = *(undefined4 *)(*(int *)(iVar14 + DAT_000721e0) + 0x18);
          iVar11 = uVar10 * 9 + -0xf0;
          goto LAB_00071f60;
        }
        if (uVar10 - 0x61 < 0x1a) {
          if ((0x12 < (uVar10 - 0x67 & 0xff)) ||
             (iVar6 = 2,
             (1 << ((int)((uVar10 - 0x67) * 0x1000000) >> 0x18 & 0xffU) & DAT_000721e4) == 0)) {
            iVar6 = 1;
          }
          iVar6 = iVar4 + iVar6;
          uVar7 = *(undefined4 *)(*(int *)(iVar14 + DAT_000721e0) + 0x18);
          iVar11 = uVar10 * 9 + DAT_000721e8;
          goto LAB_00071f62;
        }
        if ((uVar10 + 0x50 & 0xff) < 0x19) {
          uVar10 = KStoJohabBytes();
          bVar1 = *(byte *)(*(int *)(iVar14 + DAT_000721ec) + ((int)uVar10 >> 10 & 0x1fU));
          uVar9 = (uint)bVar1;
          iVar11 = (int)(char)bVar1;
          bVar1 = *(byte *)(*(int *)(iVar14 + DAT_000721f0) + ((int)uVar10 >> 5 & 0x1fU));
          bVar2 = *(byte *)(*(int *)(iVar14 + DAT_000721f4) + (uVar10 & 0x1f));
          if (bVar1 < 0x15) {
            iVar6 = 2;
            if (((1 << (uint)bVar1 & DAT_000721f8) == 0) &&
               (iVar6 = 1, (1 << (uint)bVar1 & DAT_000721fc) == 0)) goto LAB_00072036;
          }
          else {
LAB_00072036:
            iVar6 = -1;
          }
          puVar13 = *(undefined4 **)(iVar14 + DAT_000721e0);
          if ((char)bVar2 == 0) {
            if (iVar6 == 1) {
              uVar7 = *puVar13;
              iVar6 = 10;
LAB_00072082:
              iVar11 = iVar6 * iVar11;
LAB_00072094:
              uVar8 = 5;
              iVar5 = param_4;
            }
            else {
              if (iVar6 != 2) {
                if (iVar11 == 0xf) {
                  iVar11 = 1;
LAB_00072078:
                  uVar7 = puVar13[2];
                  iVar6 = 6;
                  goto LAB_00072082;
                }
                if (iVar11 == 0) goto LAB_00072078;
                uVar7 = *puVar13;
                iVar6 = 6;
                iVar11 = iVar11 * 6 + 0xbe;
                goto LAB_00072094;
              }
              uVar7 = puVar13[1];
              iVar5 = param_4 + 1;
              iVar6 = 6;
              iVar11 = iVar11 * 6;
              uVar8 = 7;
            }
            GRP_DrawFontImage(iVar5,iVar4,uVar8,iVar6,uVar7,0,iVar11);
            uVar7 = puVar13[3];
            uVar8 = 0xb;
            iVar6 = (char)bVar1 * 0xb;
            iVar11 = param_4;
            iVar5 = iVar4;
          }
          else {
            if ((byte)(bVar1 - 8) < 0xc) {
              local_50 = (int)*(char *)(iVar3 + 0x71f2c + (uint)(byte)(bVar1 - 8));
            }
            else {
              local_50 = -1;
            }
            iVar5 = param_4;
            if ((local_50 == 4) || (local_50 == 1)) {
              uVar8 = puVar13[2];
              uVar7 = 5;
              iVar11 = iVar11 * 5 + 0xc;
              uVar12 = 5;
            }
            else if (iVar6 == 2) {
              uVar8 = puVar13[1];
              iVar11 = iVar11 * 5 + 0x72;
              uVar7 = 7;
              uVar12 = 5;
              iVar5 = param_4 + 1;
            }
            else {
              uVar8 = *puVar13;
              uVar12 = 6;
              iVar11 = iVar11 * 6 + 0xbe;
              uVar7 = 5;
            }
            GRP_DrawFontImage(iVar5,iVar4,uVar7,uVar12,uVar8,0,iVar11);
            if (-1 < local_50) {
              if ((bVar2 < 0x1a) && ((1 << (uint)bVar2 & DAT_00072200) != 0)) {
                if ((local_50 == 2) || (local_50 == 0)) {
                  if (uVar9 < 0x13) {
                    iVar11 = 5;
                    if (((1 << uVar9 & DAT_00072204) != 0) ||
                       (iVar11 = 3, (1 << uVar9 & DAT_00072208) != 0)) goto LAB_0007219e;
                  }
                  goto LAB_00072198;
                }
                if ((local_50 != 5) && (((local_50 != 3 && (local_50 != 6)) && (local_50 != 4))))
                goto LAB_00072198;
                iVar11 = 3;
              }
              else {
LAB_00072198:
                iVar11 = 4;
              }
LAB_0007219e:
              if (local_50 == 1) {
                if ((uVar9 < 0x10) && ((1 << uVar9 & DAT_0007220c) != 0)) {
                  if ((0x19 < bVar2) || (iVar11 = 3, (1 << (uint)bVar2 & DAT_00072200) == 0)) {
                    iVar11 = 4;
                  }
                }
                else {
                  iVar11 = 5;
                }
              }
              GRP_DrawFontImage(param_4,iVar4 + iVar11,9,3,puVar13[3],0,local_50 * 3 + 0xe7);
            }
            GRP_DrawFontImage(param_4 + 5,iVar4,4,7,puVar13[4],0,(char)bVar1 * 7);
            if ((0xf < bVar1) || (iVar11 = 1, (1 << (uint)bVar1 & DAT_000722a8) == 0)) {
              iVar11 = 0;
            }
            uVar7 = puVar13[5];
            iVar11 = param_4 + iVar11;
            iVar5 = param_5 + 7;
            iVar6 = ((char)bVar2 + -1) * 5;
            uVar8 = 5;
          }
          GRP_DrawFontImage(iVar11,iVar5,9,uVar8,uVar7,0,iVar6);
          param_4 = param_4 + 10;
          local_48 = local_48 + 1;
          goto LAB_00072290;
        }
        if (uVar10 != 0x20) {
          uVar7 = *(undefined4 *)(*(int *)(iVar14 + DAT_000721e0) + 0x1c);
          iVar11 = specialFont(uVar10);
          iVar11 = iVar11 * 9;
          iVar6 = param_5 + 2;
          uVar8 = 7;
          goto LAB_00071f68;
        }
      }
      param_4 = param_4 + 6;
    }
LAB_00072290:
    local_48 = local_48 + 1;
  } while( true );
}

