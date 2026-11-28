// deleteMultiItemPopupTouch @ 0003c770

void deleteMultiItemPopupTouch(void)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  short sVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int iVar10;
  short sVar11;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar10 = DAT_0003c908 + 0x3c782;
  iVar7 = **(int **)(iVar10 + DAT_0003c90c);
  iVar8 = **(int **)(iVar10 + DAT_0003c910);
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    piVar9 = *(int **)(iVar10 + DAT_0003c914);
    iVar3 = *piVar9;
    sVar11 = 0;
    if (iVar3 != 0) {
      sVar11 = *(short *)(iVar3 + 2);
    }
    iVar3 = closePointToRect(*puVar2,puVar2[1],iVar7 + -0x1e,iVar8 + -0x32,0x3c,0x3c);
    if (iVar3 == 0) {
      iVar3 = closePointToRect(*puVar2,puVar2[1],iVar7 + -0x1e,iVar8 + 10,0x3c,0x28);
      if (iVar3 == 0) {
        iVar3 = closePointToRect(*puVar2,puVar2[1],iVar7 + -0x5a,iVar8 + -0x14,0x3c,0x3c);
        if (iVar3 == 0) {
          iVar3 = closePointToRect(*puVar2,puVar2[1],iVar7 + 0x1e,iVar8 + -0x14,0x3c,0x3c);
          if (iVar3 == 0) {
            iVar3 = closePointToRect(*puVar2,puVar2[1],iVar7 + -0x28,iVar8 + 0x36,0x50,0x23);
            if (iVar3 == 0) {
              iVar3 = closePointToRect(*puVar2,puVar2[1],iVar7 + 0x5f,iVar8 + -0x5f,0x28,0x28);
              if (iVar3 == 0) {
                return;
              }
              setPopupType(0);
              uVar4 = 0x1c;
            }
            else {
              iVar3 = removeItemFromInvenUseIdx
                                ((int)*(short *)*piVar9,(int)**(short **)(iVar10 + DAT_0003c918),
                                 (int)**(char **)(iVar10 + DAT_0003c920));
              if (iVar3 != 0) {
                setPopupInfo(0,0xffffffff,DAT_0003c924 + 0x3c8ce,DAT_0003c928,0xffffffff,1);
              }
              uVar4 = 0x1b;
            }
            play(uVar4,0);
            return;
          }
          psVar6 = *(short **)(iVar10 + DAT_0003c918);
          sVar5 = *psVar6;
          if (sVar11 <= sVar5) {
            if (sVar5 == sVar11) {
              *psVar6 = 1;
              return;
            }
            return;
          }
          sVar5 = sVar5 + 1;
        }
        else {
          psVar6 = *(short **)(iVar10 + DAT_0003c918);
          sVar1 = *psVar6;
          sVar5 = sVar1 + -1;
          if (sVar1 < 2) {
            if (sVar1 == 1) {
              *psVar6 = sVar11;
              return;
            }
            return;
          }
        }
        *psVar6 = sVar5;
      }
      else {
        psVar6 = *(short **)(iVar10 + DAT_0003c918);
        if (*psVar6 < 0xb) {
          *psVar6 = 1;
        }
        else {
          *psVar6 = *psVar6 + -10;
        }
      }
    }
    else {
      psVar6 = *(short **)(iVar10 + DAT_0003c918);
      sVar5 = *psVar6;
      if ((DAT_0003c91c < sVar5) || ((int)sVar11 <= sVar5 + 9)) {
        *psVar6 = sVar11;
      }
      else {
        *psVar6 = sVar5 + 10;
      }
    }
  }
  return;
}

