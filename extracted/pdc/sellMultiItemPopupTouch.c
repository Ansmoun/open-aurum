// sellMultiItemPopupTouch @ 0003be84

void sellMultiItemPopupTouch(void)

{
  short sVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  uint local_24;
  
  puVar2 = (undefined4 *)getTouchEvent();
  iVar8 = DAT_0003c044 + 0x3be96;
  iVar6 = **(int **)(iVar8 + DAT_0003c048);
  iVar7 = **(int **)(iVar8 + DAT_0003c04c);
  iVar3 = readyTouchPress();
  if (iVar3 == 0) {
    puVar9 = *(uint **)(iVar8 + DAT_0003c050);
    local_24 = *puVar9;
    if (local_24 != 0) {
      local_24 = (uint)*(ushort *)(local_24 + 2);
    }
    iVar3 = closePointToRect(*puVar2,puVar2[1],iVar6 + -0x1e,iVar7 + -0x32,0x3c,0x3c);
    if (iVar3 == 0) {
      iVar3 = closePointToRect(*puVar2,puVar2[1],iVar6 + -0x1e,iVar7 + 10,0x3c,0x28);
      if (iVar3 == 0) {
        iVar3 = closePointToRect(*puVar2,puVar2[1],iVar6 + -0x5a,iVar7 + -0x14,0x3c,0x3c);
        if (iVar3 == 0) {
          iVar3 = closePointToRect(*puVar2,puVar2[1],iVar6 + 0x1e,iVar7 + -0x14,0x3c,0x3c);
          if (iVar3 == 0) {
            iVar3 = closePointToRect(*puVar2,puVar2[1],iVar6 + -0x28,iVar7 + 0x36,0x50,0x23);
            if (iVar3 == 0) {
              iVar3 = closePointToRect(*puVar2,puVar2[1],iVar6 + 0x5f,iVar7 + -0x5f,0x28,0x28);
              if (iVar3 == 0) {
                return;
              }
              setPopupType(0);
              uVar4 = 0x1c;
            }
            else {
              iVar3 = getItemSellPrice(*puVar9);
              psVar5 = *(short **)(iVar8 + DAT_0003c054);
              resetMyMoney(*psVar5 * iVar3,0);
              iVar3 = removeItemFromInvenUseIdx
                                ((int)*(short *)*puVar9,(int)*psVar5,
                                 (int)**(char **)(iVar8 + DAT_0003c05c));
              if (iVar3 != 0) {
                setPopupInfo(0,0xffffffff,DAT_0003c060 + 0x3c00c,DAT_0003c064,0xffffffff,1);
              }
              uVar4 = 0x1b;
            }
            play(uVar4,0);
          }
          else {
            psVar5 = *(short **)(iVar8 + DAT_0003c054);
            sVar1 = *psVar5;
            if (sVar1 < (short)local_24) {
              *psVar5 = sVar1 + 1;
            }
            else if (sVar1 == (short)local_24) {
              *psVar5 = 1;
            }
          }
        }
        else {
          psVar5 = *(short **)(iVar8 + DAT_0003c054);
          sVar1 = *psVar5;
          if (sVar1 < 2) {
            if (sVar1 == 1) {
              *psVar5 = (short)local_24;
            }
          }
          else {
            *psVar5 = sVar1 + -1;
          }
        }
      }
      else {
        psVar5 = *(short **)(iVar8 + DAT_0003c054);
        if (*psVar5 < 0xb) {
          *psVar5 = 1;
        }
        else {
          *psVar5 = *psVar5 + -10;
        }
      }
    }
    else {
      psVar5 = *(short **)(iVar8 + DAT_0003c054);
      sVar1 = *psVar5;
      if ((DAT_0003c058 < sVar1) || ((int)(short)local_24 <= sVar1 + 9)) {
        *psVar5 = (short)local_24;
      }
      else {
        *psVar5 = sVar1 + 10;
      }
    }
  }
  return;
}

