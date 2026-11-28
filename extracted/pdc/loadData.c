// loadData @ 0005d9b0

bool loadData(int param_1)

{
  uint uVar1;
  undefined1 uVar2;
  char cVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  void *__s;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  ushort *puVar11;
  short *psVar12;
  int iVar13;
  short *psVar14;
  undefined4 *puVar15;
  undefined4 uVar16;
  int iVar17;
  undefined1 *puVar18;
  int iVar19;
  int iVar20;
  char *pcVar21;
  int *piVar22;
  undefined1 *puVar23;
  int local_40;
  short *local_3c;
  
  __s = malloc(DAT_0005dcb0);
  iVar20 = DAT_0005dcb4;
  memset(__s,0,DAT_0005dcb0);
  iVar17 = DAT_0005dcc0;
  iVar8 = DAT_0005dcbc;
  iVar20 = iVar20 + 0x5d9ce;
  puVar15 = *(undefined4 **)(iVar20 + DAT_0005dcb8);
  *puVar15 = __s;
  **(undefined4 **)(iVar20 + iVar8) = 8;
  pcVar21 = *(char **)(iVar20 + DAT_0005dcc4);
  sprintf(pcVar21,(char *)(iVar17 + 0x5d9dc),param_1);
  FILE_LoadNSData(pcVar21,*puVar15);
  uVar16 = *puVar15;
  uVar7 = FILE_GetNSDataSize(pcVar21);
  iVar8 = decapData(uVar16,uVar7);
  if (iVar8 == 0) {
LAB_0005dbbe:
    setGamePlayStatus(1);
    setGameStatusGameMenu(0x18);
    MC_knlFree(__s);
  }
  else {
    uVar4 = readDataShort();
    **(undefined2 **)(iVar20 + DAT_0005dcc8) = uVar4;
    **(undefined2 **)(iVar20 + DAT_0005dccc) = uVar4;
    **(undefined1 **)(iVar20 + DAT_0005dcd0) = 1;
    iVar8 = getUnitFromPool();
    piVar22 = *(int **)(iVar20 + DAT_0005dcd4);
    *piVar22 = iVar8;
    readDataUnit();
    uVar2 = readDataByte();
    **(undefined1 **)(iVar20 + DAT_0005dcd8) = uVar2;
    uVar2 = readDataByte();
    **(undefined1 **)(iVar20 + DAT_0005dcdc) = uVar2;
    sVar5 = readDataShort();
    puVar11 = *(ushort **)(iVar20 + DAT_0005dce0);
    *puVar11 = sVar5 - 0x7bU;
    if ((ushort)(sVar5 - 0x7bU) < 0x191) {
      sVar5 = readDataShort();
      uVar6 = sVar5 - 0x141;
      **(ushort **)(iVar20 + DAT_0005dce4) = uVar6;
      if (uVar6 <= DAT_0005dce8) {
        **(short **)(iVar20 + DAT_0005dcec) = uVar6 + *puVar11;
        sVar5 = readDataShort();
        puVar11 = *(ushort **)(iVar20 + DAT_0005dcf0);
        *puVar11 = sVar5 - 0xdeU;
        if ((ushort)(sVar5 - 0xdeU) < 0x191) {
          sVar5 = readDataShort();
          uVar9 = DAT_0005dce8;
          uVar6 = sVar5 - 0x6f;
          **(ushort **)(iVar20 + DAT_0005dcf4) = uVar6;
          if (uVar6 <= uVar9) {
            **(short **)(iVar20 + DAT_0005dcf8) = uVar6 + *puVar11;
            sVar5 = readDataShort();
            puVar11 = *(ushort **)(iVar20 + DAT_0005dcfc);
            *puVar11 = sVar5 - 0x14dU;
            if ((ushort)(sVar5 - 0x14dU) < 0x191) {
              sVar5 = readDataShort();
              uVar9 = DAT_0005dce8;
              uVar6 = sVar5 - 0xd3;
              **(ushort **)(iVar20 + DAT_0005dd00) = uVar6;
              if (uVar6 <= uVar9) {
                **(short **)(iVar20 + DAT_0005dd04) = uVar6 + *puVar11;
                sVar5 = readDataShort();
                puVar11 = *(ushort **)(iVar20 + DAT_0005dd08);
                *puVar11 = sVar5 - 0x138U;
                if ((ushort)(sVar5 - 0x138U) < 0x191) {
                  sVar5 = readDataShort();
                  uVar9 = DAT_0005dce8;
                  uVar6 = sVar5 - 0x70;
                  **(ushort **)(iVar20 + DAT_0005dd0c) = uVar6;
                  uVar1 = DAT_0005dd14;
                  if (uVar6 <= uVar9) {
                    **(short **)(iVar20 + DAT_0005dd10) = uVar6 + *puVar11;
                    uVar4 = readDataShort();
                    **(undefined2 **)(iVar20 + DAT_0005dd18) = uVar4;
                    uVar4 = readDataShort();
                    **(undefined2 **)(iVar20 + DAT_0005dd1c) = uVar4;
                    uVar4 = readDataShort();
                    **(undefined2 **)(iVar20 + DAT_0005dd20) = uVar4;
                    uVar4 = readDataShort();
                    **(undefined2 **)(iVar20 + DAT_0005dd24) = uVar4;
                    uVar4 = readDataShort();
                    **(undefined2 **)(iVar20 + DAT_0005dd28) = uVar4;
                    iVar8 = readDataInt();
                    uVar9 = iVar8 + DAT_0005dd30;
                    **(uint **)(iVar20 + DAT_0005dd2c) = uVar9;
                    if (uVar9 <= uVar1) {
                      iVar8 = readDataInt();
                      uVar9 = iVar8 + DAT_0005dd34;
                      **(uint **)(iVar20 + DAT_0005dd38) = uVar9;
                      if (uVar9 <= uVar1) {
                        iVar8 = readDataInt();
                        iVar17 = 0;
                        uVar9 = iVar8 + DAT_0005dd40;
                        **(uint **)(iVar20 + DAT_0005dd3c) = uVar9;
                        if (uVar9 <= DAT_0005dd44) {
                          do {
                            uVar2 = readDataBoolean();
                            *(undefined1 *)(*(int *)(iVar20 + DAT_0005dd48) + iVar17) = uVar2;
                            iVar17 = iVar17 + 1;
                          } while (iVar17 != 0x11);
                          uVar2 = readDataBoolean();
                          puVar18 = *(undefined1 **)(iVar20 + DAT_0005dd4c);
                          *puVar18 = uVar2;
                          uVar2 = readDataBoolean();
                          iVar8 = DAT_0005dd50;
                          puVar18[1] = uVar2;
                          puVar18 = *(undefined1 **)(iVar20 + iVar8);
                          *puVar18 = 0x70;
                          psVar12 = *(short **)(iVar20 + DAT_0005dd54);
                          iVar8 = 0;
                          do {
                            iVar17 = iVar8 + 1;
                            readDataItem(psVar12 + iVar8 * 0x35);
                            iVar8 = iVar17;
                          } while (iVar17 != 0x70);
                          iVar8 = 0;
                          do {
                            if (*psVar12 == -1) {
                              *puVar18 = (char)iVar8;
                              break;
                            }
                            iVar8 = iVar8 + 1;
                            psVar12 = psVar12 + 0x35;
                          } while (iVar8 != 0x70);
                          puVar18 = *(undefined1 **)(iVar20 + DAT_0005dd58);
                          *puVar18 = 0x20;
                          psVar12 = *(short **)(iVar20 + DAT_0005dd5c);
                          iVar8 = 0;
                          do {
                            iVar17 = iVar8 + 1;
                            readDataItem(psVar12 + iVar8 * 0x35);
                            iVar8 = iVar17;
                          } while (iVar17 != 0x20);
                          iVar8 = 0;
                          do {
                            if (*psVar12 == -1) {
                              *puVar18 = (char)iVar8;
                              break;
                            }
                            iVar8 = iVar8 + 1;
                            psVar12 = psVar12 + 0x35;
                          } while (iVar8 != 0x20);
                          puVar18 = *(undefined1 **)(iVar20 + DAT_0005dd60);
                          *puVar18 = 0x30;
                          local_40 = 0;
                          local_3c = *(short **)(iVar20 + DAT_0005dd64);
                          do {
                            readDataItem(local_3c + local_40 * 0x35);
                            local_40 = local_40 + 1;
                          } while (local_40 != 0x30);
                          iVar8 = 0;
                          psVar12 = local_3c;
                          do {
                            if (*psVar12 == -1) {
                              *puVar18 = (char)iVar8;
                              break;
                            }
                            iVar8 = iVar8 + 1;
                            psVar12 = psVar12 + 0x35;
                          } while (iVar8 != 0x30);
                          iVar13 = *piVar22;
                          iVar19 = 0;
                          iVar10 = *(int *)(iVar13 + 0x1c);
                          iVar8 = *(int *)(iVar13 + 0x20);
                          iVar17 = *(int *)(iVar13 + 0x24);
                          iVar13 = *(int *)(iVar13 + 0x28);
                          puVar18 = *(undefined1 **)(iVar20 + DAT_0005dfd0);
                          *puVar18 = 8;
                          psVar12 = *(short **)(iVar20 + DAT_0005dfd4);
                          do {
                            psVar14 = psVar12 + iVar19 * 0x35;
                            readDataItem(psVar14);
                            if (-1 < *psVar14) {
                              wearItemWithData(*piVar22,psVar14,(int)(char)iVar19);
                            }
                            iVar19 = iVar19 + 1;
                          } while (iVar19 != 8);
                          iVar19 = 0;
                          do {
                            if (*psVar12 == -1) {
                              *puVar18 = (char)iVar19;
                              break;
                            }
                            iVar19 = iVar19 + 1;
                            psVar12 = psVar12 + 0x35;
                          } while (iVar19 != 8);
                          iVar19 = 0;
                          do {
                            uVar2 = readDataByte();
                            *(undefined1 *)(*(int *)(iVar20 + DAT_0005dfd8) + iVar19) = uVar2;
                            iVar19 = iVar19 + 1;
                          } while (iVar19 != 0x62);
                          iVar19 = 0;
                          do {
                            uVar2 = readDataByte();
                            *(undefined1 *)(*(int *)(iVar20 + DAT_0005dfdc) + iVar19) = uVar2;
                            iVar19 = iVar19 + 1;
                          } while (iVar19 != 6);
                          puVar18 = *(undefined1 **)(iVar20 + DAT_0005dfe0);
                          puVar23 = puVar18 + 0x12;
                          do {
                            uVar2 = readDataByte();
                            *puVar18 = uVar2;
                            uVar2 = readDataByte();
                            puVar18[1] = uVar2;
                            uVar2 = readDataByte();
                            puVar18[2] = uVar2;
                            puVar18 = puVar18 + 3;
                          } while (puVar18 != puVar23);
                          uVar2 = readDataByte();
                          **(undefined1 **)(iVar20 + DAT_0005dfe4) = uVar2;
                          piVar22 = *(int **)(iVar20 + DAT_0005dfe8);
                          iVar19 = *piVar22;
                          if ((*(int *)(iVar19 + 0x1c) < iVar10) &&
                             (iVar8 == *(int *)(iVar19 + 0x20))) {
                            *(int *)(iVar19 + 0x1c) = iVar10;
                          }
                          if ((*(int *)(iVar19 + 0x24) < iVar17) &&
                             (iVar13 == *(int *)(iVar19 + 0x28))) {
                            *(int *)(iVar19 + 0x24) = iVar17;
                          }
                          iVar8 = 0;
                          pcVar21 = *(char **)(iVar20 + DAT_0005dfec);
                          *pcVar21 = '\0';
                          do {
                            iVar17 = readDataBoolean();
                            *(char *)(*(int *)(iVar20 + DAT_0005dff0) + iVar8) = (char)iVar17;
                            if (iVar17 != 0) {
                              *pcVar21 = *pcVar21 + '\x01';
                            }
                            iVar8 = iVar8 + 1;
                          } while (iVar8 != 0x22);
                          iVar8 = 0;
                          do {
                            uVar4 = readDataShort();
                            *(undefined2 *)(*(int *)(iVar20 + DAT_0005dff4) + iVar8) = uVar4;
                            iVar8 = iVar8 + 2;
                          } while (iVar8 != 0x14e);
                          sVar5 = readDataShort();
                          psVar12 = *(short **)(iVar20 + DAT_0005dff8);
                          *psVar12 = sVar5;
                          for (iVar8 = 0; iVar8 < *psVar12; iVar8 = iVar8 + 1) {
                            uVar4 = readDataShort();
                            *(undefined2 *)(*(int *)(iVar20 + DAT_0005dffc) + iVar8 * 2) = uVar4;
                          }
                          iVar17 = 0;
                          iVar8 = *(int *)(iVar20 + DAT_0005e000);
                          do {
                            readDataQuickSlot(iVar17 * 10 + iVar8);
                            cVar3 = (char)iVar17;
                            iVar17 = iVar17 + 1;
                            resetSlotSum((int)cVar3);
                          } while (iVar17 != 8);
                          iVar8 = 0;
                          do {
                            uVar4 = readDataShort();
                            *(undefined2 *)(*(int *)(iVar20 + DAT_0005e004) + iVar8) = uVar4;
                            iVar8 = iVar8 + 2;
                          } while (iVar8 != 0x140);
                          iVar8 = 0;
                          do {
                            uVar2 = readDataBoolean();
                            *(undefined1 *)(*(int *)(iVar20 + DAT_0005e008) + iVar8) = uVar2;
                            iVar8 = iVar8 + 1;
                          } while (iVar8 != 0x1e);
                          uVar2 = readDataByte();
                          iVar8 = 0;
                          **(undefined1 **)(iVar20 + DAT_0005e00c) = uVar2;
                          do {
                            uVar2 = readDataBoolean();
                            *(undefined1 *)(*(int *)(iVar20 + DAT_0005e010) + iVar8) = uVar2;
                            iVar8 = iVar8 + 1;
                          } while (iVar8 != 9);
                          uVar4 = readDataShort();
                          **(undefined2 **)(iVar20 + DAT_0005e014) = uVar4;
                          uVar4 = readDataShort();
                          **(undefined2 **)(iVar20 + DAT_0005e018) = uVar4;
                          uVar4 = readDataShort();
                          **(undefined2 **)(iVar20 + DAT_0005e01c) = uVar4;
                          uVar2 = readDataBoolean();
                          **(undefined1 **)(iVar20 + DAT_0005e020) = uVar2;
                          uVar2 = readDataByte();
                          **(undefined1 **)(iVar20 + DAT_0005e024) = uVar2;
                          uVar2 = readDataByte();
                          **(undefined1 **)(iVar20 + DAT_0005e028) = uVar2;
                          uVar2 = readDataBoolean();
                          **(undefined1 **)(iVar20 + DAT_0005e02c) = uVar2;
                          iVar8 = readDataByte();
                          if (iVar8 == 1) {
                            puVar18 = *(undefined1 **)(iVar20 + DAT_0005e030);
                            *puVar18 = 0x60;
                            iVar8 = *(int *)(iVar20 + DAT_0005e034);
                            iVar20 = 0x30;
                            do {
                              iVar17 = iVar20 * 0x6a;
                              iVar20 = iVar20 + 1;
                              readDataItem(iVar17 + iVar8);
                            } while (iVar20 != 0x60);
                            iVar20 = 0;
                            do {
                              if (*local_3c == -1) {
                                *puVar18 = (char)iVar20;
                                break;
                              }
                              iVar20 = iVar20 + 1;
                              local_3c = local_3c + 0x35;
                            } while (iVar20 != 0x60);
                          }
                          resetMyStat(*piVar22);
                          MC_knlFree(__s);
                          loadGemDataFromFile();
                          iVar20 = shareLoadData();
                          return iVar20 != 0;
                        }
                        goto LAB_0005dbbe;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    setGamePlayStatus(1);
    setGameStatusGameMenu(0x18);
    MC_knlFree(__s);
  }
  return false;
}

