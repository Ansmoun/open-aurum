// drawProcessItem @ 00049e24

void drawProcessItem(int param_1,int param_2)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  int extraout_r1;
  int extraout_r1_00;
  char cVar9;
  short *psVar10;
  uint uVar11;
  short sVar12;
  int iVar13;
  int extraout_r3;
  undefined4 uVar14;
  int iVar15;
  char *pcVar16;
  void *__dest;
  int iVar17;
  short *psVar18;
  short sVar19;
  undefined4 uVar20;
  
  iVar17 = DAT_0004a11c;
  drawBaseResultPopup(param_1,param_2,0xb4,0x53);
  iVar17 = iVar17 + 0x49e3c;
  psVar10 = *(short **)(iVar17 + DAT_0004a120);
  sVar3 = *psVar10;
  pcVar16 = *(char **)(iVar17 + DAT_0004a124);
  if (sVar3 == 0x84) {
    pcVar8 = (char *)(DAT_0004a12c + 0x49e6e);
LAB_00049e6c:
    strcpy(pcVar16,pcVar8);
  }
  else {
    if (0x84 < sVar3) {
      if (sVar3 == 0x8a) {
        pcVar8 = (char *)(DAT_0004a128 + 0x49e68);
      }
      else {
        if ((sVar3 < 0x8a) || (0x8d < sVar3)) goto LAB_00049ef4;
        pcVar8 = *(char **)(iVar17 + DAT_0004a134);
      }
      goto LAB_00049e6c;
    }
    if (sVar3 == 0x2b) {
      strcpy(pcVar16,*(char **)(iVar17 + DAT_0004a138));
      GRP_SetColor(DAT_0004a13c);
      GRP_FillBox(param_1 + 0x3e,param_2 + 0x20,0x14,0x14,0,1);
      sVar3 = getRandom(0x364);
      iVar13 = *(int *)(iVar17 + DAT_0004a140) + sVar3 * 9;
      GRP_DrawSubImage(param_1 + 0x41,param_2 + 0x23,0x12,0x12,
                       *(undefined4 *)(*(char *)(iVar13 + 8) * 4 + *(int *)(iVar17 + DAT_0004a144)),
                       *(char *)(iVar13 + 3) * 0x12,0,0,0);
    }
    else if (sVar3 == 0x83) {
      pcVar8 = (char *)(DAT_0004a130 + 0x49e7a);
      goto LAB_00049e6c;
    }
  }
LAB_00049ef4:
  GRP_SetColor(DAT_0004a148);
  GL_DrawString(pcVar16,param_1 + 0x5a,param_2 + 9,1);
  pcVar8 = *(char **)(iVar17 + DAT_0004a14c);
  uVar4 = __divsi3(*pcVar8 * 0x6f,0x14);
  drawGage(param_1 + 0x1f,param_2 + 0x3a,0x73,uVar4);
  cVar1 = *pcVar8;
  *pcVar8 = cVar1 + '\x01';
  if ((char)(cVar1 + '\x01') < '\x15') {
    FUN_0004a760();
  }
  setPopupType(0);
  iVar13 = (int)*psVar10;
  if (iVar13 == 0x84) {
    cVar9 = 'd';
    psVar18 = *(short **)(iVar17 + DAT_0004a4fc);
    cVar1 = (char)psVar18[6];
    if ('\x03' < cVar1) {
      if (cVar1 < '\f') {
        cVar9 = cVar1 * -9 + '\x7f';
      }
      else {
        cVar9 = '\n';
        if (cVar1 < '\x0e') {
          cVar9 = '\x19';
        }
      }
    }
    iVar13 = *(int *)(iVar17 + DAT_0004a4dc);
    pcVar8 = *(char **)(iVar17 + DAT_0004a4e0);
    if (*(byte *)(*(int *)(iVar17 + DAT_0004a500) + *psVar18 * 9) < 9) {
      iVar5 = getRandom(100);
      if (cVar9 < iVar5) {
        if ((*(short *)(iVar13 + *pcVar8 * 0x6a) != 0x31c) &&
           (cVar1 = (char)psVar18[6], '\x05' < cVar1)) {
          sVar3 = psVar18[7];
          if (cVar1 < '\v') {
            cVar9 = *(char *)(DAT_0004a510 + 0x4a445 + (uint)(byte)(cVar1 - 2));
            *(char *)(psVar18 + 6) = cVar1 + -1;
            psVar18[7] = sVar3 - cVar9;
            psVar18[10] = psVar18[10] - (short)cVar9;
            psVar18[0xb] = psVar18[0xb] - (short)cVar9;
          }
          else {
            *(undefined1 *)(psVar18 + 6) = 0;
            psVar18[10] = psVar18[10] - sVar3;
            psVar18[0xb] = psVar18[0xb] - sVar3;
            psVar18[7] = 0;
          }
        }
        pcVar16 = (char *)(DAT_0004a514 + 0x4a454);
        goto LAB_0004a534;
      }
      sVar3 = psVar18[6];
      sVar12 = 2;
      *(char *)(psVar18 + 6) = (char)sVar3 + '\x01';
      iVar5 = DAT_0004a508;
      uVar11 = (uint)(byte)((char)sVar3 - 1);
      if (uVar11 < 0xe) {
        sVar12 = (short)*(char *)(DAT_0004a504 + 0x4a3c5 + uVar11);
      }
      psVar18[7] = sVar12 + psVar18[7];
      psVar18[10] = sVar12 + psVar18[10];
      psVar18[0xb] = sVar12 + psVar18[0xb];
      pcVar6 = (char *)getLocalizedString(iVar5 + 0x4a3bc);
      sprintf(pcVar16,pcVar6,(int)sVar12);
      iVar5 = DAT_0004a50c + 0x4a3e0;
    }
    else {
      iVar7 = getRandom(100);
      iVar5 = DAT_0004a518;
      if (cVar9 < iVar7) {
        if ((*(short *)(iVar13 + *pcVar8 * 0x6a) != 0x31c) &&
           (cVar1 = (char)psVar18[6], '\x05' < cVar1)) {
          if (cVar1 < '\v') {
            *(char *)(psVar18 + 6) = cVar1 + -1;
            psVar18[7] = psVar18[7] + -2;
            psVar18[10] = psVar18[10] + -2;
          }
          else {
            *(undefined1 *)(psVar18 + 6) = 0;
            psVar18[10] = psVar18[10] - psVar18[7];
            psVar18[7] = 0;
          }
        }
        pcVar16 = (char *)(DAT_0004a764 + 0x4a534);
LAB_0004a534:
        uVar20 = 1;
        uVar4 = 0xffffffff;
        iVar5 = 0;
        uVar14 = DAT_0004a768;
        goto LAB_0004a53e;
      }
      *(char *)(psVar18 + 6) = (char)psVar18[6] + '\x01';
      psVar18[7] = psVar18[7] + 2;
      psVar18[10] = psVar18[10] + 2;
      pcVar6 = (char *)getLocalizedString(iVar5 + 0x4a46e);
      sprintf(pcVar16,pcVar6,2);
      iVar5 = DAT_0004a51c + 0x4a48e;
    }
    uVar20 = 2;
    uVar4 = DAT_0004a4d4;
    uVar14 = DAT_0004a4d4;
LAB_0004a53e:
    setPopupInfo(iVar5,uVar4,pcVar16,uVar14,0xffffffff,uVar20);
    cVar1 = *pcVar8;
    iVar5 = iVar13 + cVar1 * 0x6a;
    sVar3 = *(short *)(iVar5 + 2) + -1;
    *(short *)(iVar5 + 2) = sVar3;
    if (sVar3 < 1) {
      removeCopyItem((int)*(short *)(iVar13 + cVar1 * 0x6a));
    }
    if (**(char **)(iVar17 + DAT_0004a76c) == '\x01') {
      pcVar16 = *(char **)(iVar17 + DAT_0004a770);
      iVar13 = *(int *)(iVar17 + DAT_0004a774);
      setItem(*pcVar16 * 0x6a + iVar13,(int)*psVar18,(int)(char)psVar18[9]);
      memcpy((void *)(iVar13 + *pcVar16 * 0x6a),psVar18,0x6a);
      saveData((int)**(char **)(iVar17 + DAT_0004a778));
      saveList();
    }
    else if (**(char **)(iVar17 + DAT_0004a76c) == '\x02') {
      iVar5 = searchEmptyIdx(iVar13,(int)**(char **)(iVar17 + DAT_0004a77c));
      __dest = (void *)(iVar13 + iVar5 * 0x6a);
      setItem(__dest,(int)*psVar18,(int)(char)psVar18[9]);
      memcpy(__dest,psVar18,0x6a);
      pcVar16 = *(char **)(iVar17 + DAT_0004a780);
      *pcVar16 = *pcVar16 + '\x01';
      saveData((int)**(char **)(iVar17 + DAT_0004a778));
      saveList();
      cVar1 = *pcVar16;
      *(undefined2 *)(iVar13 + iVar5 * 0x6a) = 0xffff;
      *pcVar16 = cVar1 + -1;
    }
    resetMyStat(**(undefined4 **)(iVar17 + DAT_0004a784));
    *psVar10 = 0;
    **(undefined1 **)(iVar17 + DAT_0004a788) = 0;
    *pcVar8 = -1;
    FUN_0004a760();
    return;
  }
  if (0x84 < iVar13) {
    if (iVar13 == 0x8b) {
      cVar1 = '\0';
      pcVar16 = *(char **)(iVar17 + DAT_0004a154);
      iVar13 = *(int *)(iVar17 + DAT_0004a17c);
      do {
        if (cVar1 == '\0') {
          iVar5 = iVar13 + *pcVar16 * 0xe;
          sVar3 = *(short *)(iVar5 + 2);
          sVar12 = *(short *)(iVar5 + 4);
        }
        else {
          iVar5 = iVar13 + *pcVar16 * 0xe;
          if (cVar1 == '\x01') {
            sVar3 = *(short *)(iVar5 + 6);
            sVar12 = *(short *)(iVar5 + 8);
          }
          else {
            sVar3 = *(short *)(iVar5 + 10);
            sVar12 = *(short *)(iVar5 + 0xc);
          }
        }
        sVar19 = 0;
        iVar5 = (int)sVar3;
        if (-1 < iVar5) {
          for (; sVar19 < sVar12; sVar19 = sVar19 + 1) {
            iVar15 = *(int *)(iVar17 + DAT_0004a170);
            iVar7 = itemUseFirstIdx(iVar15,(int)**(char **)(iVar17 + DAT_0004a16c),iVar5);
            iVar15 = iVar15 + iVar7 * 0x6a;
            sVar3 = *(short *)(iVar15 + 2) + -1;
            *(short *)(iVar15 + 2) = sVar3;
            if (sVar3 < 1) {
              removeCopyItem(iVar5);
            }
          }
        }
        cVar1 = cVar1 + '\x01';
      } while (cVar1 != '\x03');
      putItemToInven((int)*(short *)(iVar13 + *pcVar16 * 0xe),1,0);
      setPopupInfo(0,0xffffffff,DAT_0004a4d0 + 0x4a1be,DAT_0004a4d4,0xffffffff,1);
      checkCraftCrystal();
      FUN_0004a760();
      return;
    }
    if (iVar13 == 0x8c) {
      cVar1 = '\0';
      pcVar16 = *(char **)(iVar17 + DAT_0004a154);
      resetMyMoney((int)*(char *)(*(int *)(iVar17 + DAT_0004a150) + (int)*pcVar16),1);
      iVar5 = *(int *)(iVar17 + DAT_0004a158);
      iVar13 = extraout_r1;
      do {
        iVar7 = iVar5 + *pcVar16 * 0xe;
        if (cVar1 == '\0') {
          sVar3 = *(short *)(iVar7 + 2);
          sVar12 = *(short *)(iVar7 + 4);
        }
        else if (cVar1 == '\x01') {
          sVar3 = *(short *)(iVar7 + 6);
          sVar12 = *(short *)(iVar7 + 8);
        }
        else {
          sVar3 = *(short *)(iVar7 + 10);
          sVar12 = *(short *)(iVar7 + 0xc);
        }
        iVar7 = (int)sVar3;
        if (-1 < iVar7) {
          iVar13 = getItemInvenType(iVar7,iVar13);
          if (iVar13 == 1) {
            cVar9 = **(char **)(iVar17 + DAT_0004a164);
            iVar13 = DAT_0004a168;
LAB_00049ff8:
            iVar15 = *(int *)(iVar17 + iVar13);
          }
          else {
            if (iVar13 == 2) {
              cVar9 = **(char **)(iVar17 + DAT_0004a16c);
              iVar13 = DAT_0004a170;
              goto LAB_00049ff8;
            }
            if (iVar13 == 0) {
              cVar9 = **(char **)(iVar17 + DAT_0004a15c);
              iVar13 = DAT_0004a160;
              goto LAB_00049ff8;
            }
            cVar9 = '\0';
            iVar15 = 0;
          }
          iVar13 = itemUseFirstIdx(iVar15,(int)cVar9,iVar7);
          iVar15 = iVar15 + iVar13 * 0x6a;
          sVar12 = *(short *)(iVar15 + 2) - sVar12;
          *(short *)(iVar15 + 2) = sVar12;
          if (sVar12 < 1) {
            removeCopyItem(iVar7);
            iVar13 = extraout_r1_00;
          }
        }
        cVar1 = cVar1 + '\x01';
        if (cVar1 == '\x03') {
          iVar13 = (int)*(short *)(iVar5 + *pcVar16 * 0xe);
          cVar1 = *(char *)(*(int *)(iVar17 + DAT_0004a140) + iVar13 * 9 + 1);
          if (cVar1 == '\0') {
            iVar17 = getRandom(100);
            cVar1 = '\x02';
            if (iVar17 < 0x5a) {
              cVar1 = '\x01';
            }
          }
          putItemToInven(iVar13,1,(int)cVar1);
          setPopupInfo(0,0xffffffff,DAT_0004a174 + 0x4a07c,DAT_0004a178,0xffffffff,1);
          checkCraftAlchemy();
          FUN_0004a760();
          return;
        }
      } while( true );
    }
    if (iVar13 != 0x8a) {
      FUN_0004a760();
    }
    psVar18 = *(short **)(iVar17 + DAT_0004a4d8);
    iVar13 = getMeltingResutItemId((int)*psVar18);
    iVar5 = *(int *)(iVar17 + DAT_0004a4dc);
    pcVar8 = *(char **)(iVar17 + DAT_0004a4e0);
    uVar4 = getMeltingResultRate((int)*psVar18,(int)*(short *)(*pcVar8 * 0x6a + iVar5));
    cVar1 = *pcVar8;
    *psVar10 = 0;
    removeCopyItem((int)*(short *)(cVar1 * 0x6a + iVar5));
    removeItemFromInven((int)*psVar18,1);
    cVar1 = __divsi3((int)*(short *)(iVar5 + *pcVar8 * 0x6a + 0x10),0x1e);
    cVar9 = __divsi3(uVar4,0x14);
    cVar9 = cVar1 + '\x01' + cVar9;
    if (cVar9 == '\x01') {
      cVar9 = '\x02';
    }
    iVar5 = getRandom();
    uVar11 = (int)cVar9 & DAT_0004a4e4;
    if ((int)uVar11 < 0) {
      uVar11 = (uVar11 - 1 | 0xfffffffe) + 1;
    }
    uVar11 = ((int)cVar9 / 2 & 0xffU) + uVar11 + iVar5;
    cVar1 = (char)uVar11;
    if ((uVar11 & 0xff) == 0) {
      iVar5 = getRandom(100);
      cVar1 = '\x01';
      if (0x32 < iVar5) goto LAB_0004a29a;
    }
    else if (0 < (int)(uVar11 * 0x1000000)) {
LAB_0004a29a:
      putItemToInven(iVar13,(int)cVar1,0);
      pcVar6 = (char *)getLocalizedString(DAT_0004a4e8 + 0x4a2ae);
      uVar4 = getLocalizedString(iVar13 * 0x2d + *(int *)(iVar17 + DAT_0004a4ec));
      sprintf(pcVar16,pcVar6,uVar4,(int)cVar1);
      uVar4 = DAT_0004a4d4;
      goto LAB_0004a2ee;
    }
    pcVar16 = (char *)(DAT_0004a4f0 + 0x4a2ec);
    uVar4 = DAT_0004a4f4;
LAB_0004a2ee:
    setPopupInfo(0,0xffffffff,pcVar16,uVar4,0xffffffff,1);
    saveData((int)**(char **)(iVar17 + DAT_0004a4f8));
    saveList();
    *pcVar8 = -1;
    iVar17 = searchItemFromInven((int)*psVar18);
    if (iVar17 == 0) {
      setGamePlayStatus(4);
      changeInGameMenu(2,1);
    }
    play(0x1c,0);
    FUN_0004a760();
    return;
  }
  if (iVar13 == 0x2b) {
    FUN_0004a722();
    iVar13 = extraout_r3;
  }
  if (iVar13 != 0x83) {
    FUN_0004a760();
  }
  *psVar10 = 0;
  iVar13 = getRandom(100);
  iVar7 = (int)**(char **)(iVar17 + DAT_0004a78c);
  iVar5 = *(int *)(iVar17 + DAT_0004a790);
  iVar15 = iVar5 + iVar7 * 0x6a;
  cVar1 = *(char *)(iVar15 + 4);
  if (cVar1 == '\0') {
    if (0x32 < iVar13) {
      if (iVar13 - 0x33U < 0x2d) goto LAB_0004a676;
      goto LAB_0004a67e;
    }
    uVar2 = 1;
  }
  else {
    if (cVar1 == '\x01') {
      if (iVar13 < 0x47) {
LAB_0004a676:
        uVar2 = 2;
        goto LAB_0004a680;
      }
    }
    else if (cVar1 != '\x02') goto LAB_0004a682;
LAB_0004a67e:
    uVar2 = 3;
  }
LAB_0004a680:
  *(undefined1 *)(iVar15 + 4) = uVar2;
LAB_0004a682:
  iVar13 = iVar5 + iVar7 * 0x6a;
  if ((int)*(short *)(*(int *)(iVar17 + DAT_0004a794) + *(short *)(iVar5 + iVar7 * 0x6a) * 0x1a +
                     0x18) < (int)*(char *)(iVar13 + 4)) {
    *(char *)(iVar13 + 4) =
         (char)*(undefined2 *)(*(int *)(iVar17 + DAT_0004a794) + iVar7 * 0x1a + 0x18);
  }
  cVar1 = *(char *)(iVar5 + iVar7 * 0x6a + 4);
  removeItemFromInvenUseIdx
            ((int)*(short *)**(undefined4 **)(iVar17 + DAT_0004a798),1,
             (int)**(char **)(iVar17 + DAT_0004a79c));
  saveData((int)**(char **)(iVar17 + DAT_0004a778));
  saveList();
  setGamePlayStatus(4);
  changeInGameMenu(2,1);
  pcVar8 = (char *)getLocalizedString(DAT_0004a7a0 + 0x4a6fc);
  sprintf(pcVar16,pcVar8,(int)cVar1);
  setPopupInfo(DAT_0004a7a8 + 0x4a71a,DAT_0004a7a4,pcVar16,DAT_0004a7a4,0xffffffff,2);
  FUN_0004a760();
  return;
}

