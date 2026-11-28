// LzmaDecode @ 0007a968

undefined4
LzmaDecode(uint *param_1,byte *param_2,int param_3,int *param_4,int param_5,uint param_6,
          uint *param_7)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined2 *puVar6;
  uint uVar7;
  uint uVar8;
  undefined2 *puVar9;
  byte *pbVar10;
  byte *pbVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  ushort *puVar24;
  uint uVar25;
  uint local_58;
  ushort *local_50;
  uint local_4c;
  int local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  
  puVar6 = (undefined2 *)param_1[4];
  uVar7 = param_1[2];
  uVar8 = param_1[1];
  uVar14 = *param_1;
  *param_4 = 0;
  *param_7 = 0;
  uVar3 = (0x300 << (uVar14 + param_1[1] & 0xff)) + DAT_0007acb8;
  puVar9 = puVar6;
  for (uVar12 = 0; uVar12 < uVar3; uVar12 = uVar12 + 1) {
    *puVar9 = 0x400;
    puVar9 = puVar9 + 1;
  }
  iVar4 = 5;
  uVar3 = 0;
  pbVar10 = param_2 + param_3;
  pbVar11 = param_2;
  do {
    if (pbVar11 == pbVar10) {
      return 1;
    }
    iVar4 = iVar4 + -1;
    uVar3 = uVar3 << 8 | (uint)*pbVar11;
    pbVar11 = pbVar11 + 1;
  } while (iVar4 != 0);
  local_3c = 1;
  local_38 = 1;
  local_40 = 1;
  local_58 = 1;
  uVar12 = 0xffffffff;
  uVar5 = 0;
  uVar13 = 0;
  uVar20 = 0;
LAB_0007aff0:
  do {
    uVar25 = local_38;
    uVar21 = local_58;
    uVar23 = DAT_0007acbc;
    if (param_6 <= uVar13) {
LAB_0007aff8:
      if (uVar12 <= DAT_0007b018) {
        if (pbVar11 == pbVar10) {
          return 1;
        }
        pbVar11 = pbVar11 + 1;
      }
      *param_4 = (int)pbVar11 - (int)param_2;
      *param_7 = uVar13;
      return 0;
    }
    if (uVar12 <= DAT_0007acbc) {
      if (pbVar11 == pbVar10) {
        return 1;
      }
      uVar12 = uVar12 << 8;
      uVar3 = uVar3 << 8 | (uint)*pbVar11;
      pbVar11 = pbVar11 + 1;
    }
    uVar18 = (1 << (uVar7 & 0xff)) - 1U & uVar13;
    iVar4 = uVar5 * 0x10 + uVar18;
    puVar24 = puVar6 + iVar4;
    uVar2 = *puVar24;
    uVar19 = (uint)uVar2;
    uVar22 = uVar19 * (uVar12 >> 0xb);
    if (uVar22 <= uVar3) {
      uVar12 = uVar12 - uVar22;
      uVar3 = uVar3 - uVar22;
      *puVar24 = uVar2 - (short)((int)uVar19 >> 5);
      uVar20 = DAT_0007acbc;
      if (uVar12 <= uVar23) {
        if (pbVar11 == pbVar10) {
          return 1;
        }
        uVar12 = uVar12 * 0x100;
        uVar3 = uVar3 * 0x100 | (uint)*pbVar11;
        pbVar11 = pbVar11 + 1;
      }
      puVar24 = puVar6 + uVar5 + 0xc0;
      uVar2 = *puVar24;
      uVar22 = (uint)uVar2;
      uVar23 = uVar22 * (uVar12 >> 0xb);
      if (uVar3 < uVar23) {
        *puVar24 = uVar2 + (short)((int)(0x800 - uVar22) >> 5);
        if ((int)uVar5 < 7) {
          uVar5 = 0;
        }
        else {
          uVar5 = 3;
        }
        local_3c = local_38;
        local_38 = local_40;
        local_40 = local_58;
        iVar4 = DAT_0007acc4;
      }
      else {
        uVar12 = uVar12 - uVar23;
        uVar3 = uVar3 - uVar23;
        *puVar24 = uVar2 - (short)((int)uVar22 >> 5);
        if (uVar12 <= uVar20) {
          if (pbVar11 == pbVar10) {
            return 1;
          }
          uVar12 = uVar12 * 0x100;
          uVar3 = uVar3 * 0x100 | (uint)*pbVar11;
          pbVar11 = pbVar11 + 1;
        }
        puVar24 = puVar6 + uVar5 + 0xcc;
        uVar2 = *puVar24;
        uVar20 = (uint)uVar2;
        uVar23 = uVar20 * (uVar12 >> 0xb);
        if (uVar3 < uVar23) {
          *puVar24 = uVar2 + (short)((int)(0x800 - uVar20) >> 5);
          if (uVar23 <= DAT_0007acbc) {
            if (pbVar11 == pbVar10) {
              return 1;
            }
            uVar23 = uVar23 * 0x100;
            uVar3 = uVar3 << 8 | (uint)*pbVar11;
            pbVar11 = pbVar11 + 1;
          }
          puVar24 = puVar6 + iVar4 + 0xf0;
          uVar2 = *puVar24;
          uVar20 = (uint)uVar2;
          uVar12 = uVar20 * (uVar23 >> 0xb);
          if (uVar3 < uVar12) {
            *puVar24 = uVar2 + (short)((int)(0x800 - uVar20) >> 5);
            if (uVar13 == 0) {
              return 1;
            }
            if ((int)uVar5 < 7) {
              uVar5 = 9;
            }
            else {
              uVar5 = 0xb;
            }
            bVar1 = *(byte *)(param_5 + (uVar13 - local_58));
            uVar20 = (uint)bVar1;
            *(byte *)(param_5 + uVar13) = bVar1;
            uVar13 = uVar13 + 1;
            goto LAB_0007aff0;
          }
          uVar23 = uVar23 - uVar12;
          uVar3 = uVar3 - uVar12;
          *puVar24 = uVar2 - (short)((int)uVar20 >> 5);
        }
        else {
          uVar12 = uVar12 - uVar23;
          uVar3 = uVar3 - uVar23;
          *puVar24 = uVar2 - (short)((int)uVar20 >> 5);
          uVar20 = DAT_0007b018;
          if (uVar12 <= DAT_0007acbc) {
            if (pbVar11 == pbVar10) {
              return 1;
            }
            uVar12 = uVar12 * 0x100;
            uVar3 = uVar3 * 0x100 | (uint)*pbVar11;
            pbVar11 = pbVar11 + 1;
          }
          puVar24 = puVar6 + uVar5 + 0xd8;
          uVar2 = *puVar24;
          uVar22 = (uint)uVar2;
          uVar23 = uVar22 * (uVar12 >> 0xb);
          if (uVar3 < uVar23) {
            *puVar24 = uVar2 + (short)((int)(0x800 - uVar22) >> 5);
            local_58 = local_40;
          }
          else {
            uVar12 = uVar12 - uVar23;
            uVar3 = uVar3 - uVar23;
            *puVar24 = uVar2 - (short)((int)uVar22 >> 5);
            if (uVar12 <= uVar20) {
              if (pbVar11 == pbVar10) {
                return 1;
              }
              uVar12 = uVar12 * 0x100;
              uVar3 = uVar3 * 0x100 | (uint)*pbVar11;
              pbVar11 = pbVar11 + 1;
            }
            puVar24 = puVar6 + uVar5 + 0xe4;
            uVar2 = *puVar24;
            uVar22 = (uint)uVar2;
            uVar20 = uVar22 * (uVar12 >> 0xb);
            if (uVar3 < uVar20) {
              *puVar24 = uVar2 + (short)((int)(0x800 - uVar22) >> 5);
              local_38 = local_40;
              local_58 = uVar25;
              uVar23 = uVar20;
            }
            else {
              uVar23 = uVar12 - uVar20;
              uVar3 = uVar3 - uVar20;
              *puVar24 = uVar2 - (short)((int)uVar22 >> 5);
              local_58 = local_3c;
              local_3c = local_38;
              local_38 = local_40;
            }
          }
          local_40 = uVar21;
        }
        iVar4 = DAT_0007b01c;
        if ((int)uVar5 < 7) {
          uVar5 = 8;
        }
        else {
          uVar5 = 0xb;
        }
      }
      local_50 = (ushort *)((int)puVar6 + iVar4);
      if (uVar23 <= DAT_0007b018) {
        if (pbVar11 == pbVar10) {
          return 1;
        }
        uVar23 = uVar23 << 8;
        uVar3 = uVar3 << 8 | (uint)*pbVar11;
        pbVar11 = pbVar11 + 1;
      }
      uVar2 = *local_50;
      uVar20 = (uint)uVar2;
      uVar12 = (uVar23 >> 0xb) * uVar20;
      if (uVar3 < uVar12) {
        *local_50 = (short)((int)(0x800 - uVar20) >> 5) + uVar2;
        iVar4 = uVar18 * 0x10 + 4;
        local_4c = 0;
LAB_0007addc:
        local_50 = (ushort *)((int)local_50 + iVar4);
        iVar4 = 3;
      }
      else {
        uVar23 = uVar23 - uVar12;
        uVar3 = uVar3 - uVar12;
        *local_50 = uVar2 - (short)((int)uVar20 >> 5);
        if (uVar23 <= DAT_0007b018) {
          if (pbVar11 == pbVar10) {
            return 1;
          }
          uVar23 = uVar23 * 0x100;
          uVar3 = uVar3 * 0x100 | (uint)*pbVar11;
          pbVar11 = pbVar11 + 1;
        }
        uVar2 = local_50[1];
        uVar20 = (uint)uVar2;
        uVar21 = uVar20 * (uVar23 >> 0xb);
        if (uVar3 < uVar21) {
          local_50[1] = uVar2 + (short)((int)(0x800 - uVar20) >> 5);
          iVar4 = uVar18 * 0x10 + 0x104;
          local_4c = 8;
          uVar12 = uVar21;
          goto LAB_0007addc;
        }
        uVar12 = uVar23 - uVar21;
        uVar3 = uVar3 - uVar21;
        local_50[1] = uVar2 - (short)((int)uVar20 >> 5);
        local_50 = local_50 + 0x102;
        local_4c = 0x10;
        iVar4 = 8;
      }
      iVar16 = 1;
      local_44 = iVar4;
      do {
        if (uVar12 <= DAT_0007b018) {
          if (pbVar11 == pbVar10) {
            return 1;
          }
          uVar12 = uVar12 << 8;
          uVar3 = uVar3 << 8 | (uint)*pbVar11;
          pbVar11 = pbVar11 + 1;
        }
        iVar15 = iVar16 * 2;
        puVar24 = local_50 + iVar16;
        uVar2 = *puVar24;
        uVar20 = (uint)uVar2;
        uVar23 = uVar20 * (uVar12 >> 0xb);
        if (uVar3 < uVar23) {
          *puVar24 = uVar2 + (short)((int)(0x800 - uVar20) >> 5);
          uVar12 = uVar23;
        }
        else {
          uVar12 = uVar12 - uVar23;
          uVar3 = uVar3 - uVar23;
          *puVar24 = uVar2 - (short)((int)uVar20 >> 5);
          iVar15 = iVar15 + 1;
        }
        local_44 = local_44 + -1;
        iVar16 = iVar15;
      } while (local_44 != 0);
      iVar4 = (iVar15 - (1 << iVar4)) + local_4c;
      if (uVar5 < 4) {
        iVar16 = iVar4;
        if (3 < iVar4) {
          iVar16 = 3;
        }
        local_58 = 6;
        iVar15 = 1;
        do {
          if (uVar12 <= DAT_0007b018) {
            if (pbVar11 == pbVar10) {
              return 1;
            }
            uVar12 = uVar12 << 8;
            uVar3 = uVar3 << 8 | (uint)*pbVar11;
            pbVar11 = pbVar11 + 1;
          }
          iVar17 = iVar15 * 2;
          puVar24 = puVar6 + iVar16 * 0x40 + iVar15 + 0x1b0;
          uVar2 = *puVar24;
          uVar20 = (uint)uVar2;
          uVar23 = uVar20 * (uVar12 >> 0xb);
          if (uVar3 < uVar23) {
            *puVar24 = uVar2 + (short)((int)(0x800 - uVar20) >> 5);
            uVar12 = uVar23;
          }
          else {
            uVar12 = uVar12 - uVar23;
            uVar3 = uVar3 - uVar23;
            *puVar24 = uVar2 - (short)((int)uVar20 >> 5);
            iVar17 = iVar17 + 1;
          }
          local_58 = local_58 + -1;
          iVar15 = iVar17;
        } while (local_58 != 0);
        uVar20 = iVar17 - 0x40;
        if (3 < (int)uVar20) {
          uVar23 = uVar20 & 1 | 2;
          iVar16 = ((int)uVar20 >> 1) + -5;
          if ((int)uVar20 < 0xe) {
            uVar21 = ((int)uVar20 >> 1) - 1;
            uVar23 = uVar23 << (uVar21 & 0xff);
            iVar16 = uVar23 - uVar20;
            uVar20 = uVar23;
            iVar16 = (iVar16 + DAT_0007b020) * 2;
          }
          else {
            do {
              if (uVar12 <= DAT_0007b018) {
                if (pbVar11 == pbVar10) {
                  return 1;
                }
                uVar12 = uVar12 << 8;
                uVar3 = uVar3 << 8 | (uint)*pbVar11;
                pbVar11 = pbVar11 + 1;
              }
              uVar12 = uVar12 >> 1;
              uVar23 = uVar23 << 1;
              if (uVar12 <= uVar3) {
                uVar3 = uVar3 - uVar12;
                uVar23 = uVar23 | 1;
              }
              iVar16 = iVar16 + -1;
            } while (iVar16 != 0);
            uVar21 = 4;
            uVar20 = uVar23 << 4;
            iVar16 = DAT_0007b024;
          }
          iVar15 = 1;
          local_58 = 1;
          do {
            if (uVar12 <= DAT_0007b018) {
              if (pbVar11 == pbVar10) {
                return 1;
              }
              uVar12 = uVar12 << 8;
              uVar3 = uVar3 << 8 | (uint)*pbVar11;
              pbVar11 = pbVar11 + 1;
            }
            iVar15 = iVar15 * 2;
            puVar24 = (ushort *)((int)puVar6 + iVar15 + iVar16);
            uVar2 = *puVar24;
            uVar25 = (uint)uVar2;
            uVar23 = uVar25 * (uVar12 >> 0xb);
            if (uVar3 < uVar23) {
              *puVar24 = uVar2 + (short)((int)(0x800 - uVar25) >> 5);
              uVar12 = uVar23;
            }
            else {
              uVar12 = uVar12 - uVar23;
              uVar3 = uVar3 - uVar23;
              *puVar24 = uVar2 - (short)((int)uVar25 >> 5);
              iVar15 = iVar15 + 1;
              uVar20 = uVar20 | local_58;
            }
            uVar21 = uVar21 - 1;
            local_58 = local_58 << 1;
          } while (uVar21 != 0);
        }
        local_58 = uVar20 + 1;
        if (local_58 == 0) goto LAB_0007aff8;
        uVar5 = uVar5 + 7;
      }
      if (uVar13 < local_58) {
        return 1;
      }
      iVar4 = iVar4 + 2;
      do {
        bVar1 = *(byte *)((param_5 - local_58) + uVar13);
        uVar20 = (uint)bVar1;
        iVar4 = iVar4 + -1;
        *(byte *)(param_5 + uVar13) = bVar1;
        uVar13 = uVar13 + 1;
        if (param_6 <= uVar13) break;
      } while (iVar4 != 0);
      goto LAB_0007aff0;
    }
    *puVar24 = uVar2 + (short)((int)(0x800 - uVar19) >> 5);
    iVar4 = (((int)uVar20 >> (8 - uVar14 & 0xff)) +
            (((1 << (uVar8 & 0xff)) - 1U & uVar13) << (uVar14 & 0xff))) * 0x600 + DAT_0007acc0;
    if ((int)uVar5 < 7) {
      uVar23 = 1;
LAB_0007aa6c:
      uVar12 = uVar22;
LAB_0007ab34:
      while ((int)uVar23 < 0x100) {
        if (uVar12 <= DAT_0007acbc) {
          if (pbVar11 == pbVar10) {
            return 1;
          }
          uVar12 = uVar12 << 8;
          uVar3 = uVar3 << 8 | (uint)*pbVar11;
          pbVar11 = pbVar11 + 1;
        }
        uVar23 = uVar23 * 2;
        puVar24 = (ushort *)((int)puVar6 + uVar23 + iVar4);
        uVar2 = *puVar24;
        uVar20 = (uint)uVar2;
        uVar21 = uVar20 * (uVar12 >> 0xb);
        if (uVar3 < uVar21) {
          *puVar24 = uVar2 + (short)((int)(0x800 - uVar20) >> 5);
          uVar12 = uVar21;
        }
        else {
          uVar12 = uVar12 - uVar21;
          uVar3 = uVar3 - uVar21;
          *puVar24 = uVar2 - (short)((int)uVar20 >> 5);
          uVar23 = uVar23 + 1;
        }
      }
    }
    else {
      local_4c = (uint)*(byte *)(param_5 + (uVar13 - local_58));
      uVar23 = 1;
      uVar12 = uVar22;
      do {
        if (uVar12 <= DAT_0007acbc) {
          if (pbVar11 == pbVar10) {
            return 1;
          }
          uVar12 = uVar12 << 8;
          uVar3 = uVar3 << 8 | (uint)*pbVar11;
          pbVar11 = pbVar11 + 1;
        }
        local_4c = local_4c << 1;
        uVar20 = local_4c & 0x100;
        puVar24 = (ushort *)((int)puVar6 + (uVar23 + 0x100 + uVar20) * 2 + iVar4);
        uVar2 = *puVar24;
        uVar21 = (uint)uVar2;
        uVar22 = uVar21 * (uVar12 >> 0xb);
        if (uVar3 < uVar22) {
          *puVar24 = uVar2 + (short)((int)(0x800 - uVar21) >> 5);
          uVar23 = uVar23 << 1;
          if (uVar20 != 0) goto LAB_0007aa6c;
          uVar12 = uVar22;
        }
        else {
          uVar12 = uVar12 - uVar22;
          uVar3 = uVar3 - uVar22;
          *puVar24 = uVar2 - (short)((int)uVar21 >> 5);
          uVar23 = uVar23 * 2 + 1;
          if (uVar20 == 0) goto LAB_0007ab34;
        }
      } while ((int)uVar23 < 0x100);
    }
    uVar20 = uVar23 & 0xff;
    *(char *)(param_5 + uVar13) = (char)uVar23;
    uVar13 = uVar13 + 1;
    if ((int)uVar5 < 4) {
      uVar5 = 0;
    }
    else if ((int)uVar5 < 10) {
      uVar5 = uVar5 - 3;
    }
    else {
      uVar5 = uVar5 - 6;
    }
  } while( true );
}

