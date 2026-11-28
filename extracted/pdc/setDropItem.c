// setDropItem @ 0005e6ec

void setDropItem(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,short param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  
  iVar6 = DAT_0005e7dc + 0x5e704;
  if (param_2 != -1) {
    if ((param_2 < 0) ||
       (iVar2 = checkEquipItem((int)*(char *)(param_2 * 9 + *(int *)(iVar6 + DAT_0005e7e0))),
       iVar2 == 0)) {
      iVar2 = 0;
      psVar5 = *(short **)(iVar6 + DAT_0005e7f4);
      psVar4 = psVar5;
      do {
        if (*psVar4 == -1) {
          psVar5[iVar2 * 0x2a] = (short)param_2;
          cPtO(param_3);
          uVar3 = cOtP();
          *(undefined4 *)(psVar5 + iVar2 * 0x2a + 2) = uVar3;
          cPtO(param_4);
          uVar3 = cOtP();
          (psVar5 + iVar2 * 0x2a + 0xc)[0] = 0xf0;
          (psVar5 + iVar2 * 0x2a + 0xc)[1] = 0;
          (psVar5 + iVar2 * 0x2a + 10)[0] = 0x19;
          iVar1 = DAT_0005e7e0;
          (psVar5 + iVar2 * 0x2a + 10)[1] = 0;
          *(undefined4 *)(psVar5 + iVar2 * 0x2a + 4) = uVar3;
          *(int *)(psVar5 + iVar2 * 0x2a + 6) = (int)param_5;
          *(undefined1 *)(psVar5 + iVar2 * 0x2a + 8) =
               *(undefined1 *)(*(int *)(iVar6 + iVar1) + param_2 * 9 + 1);
          psVar5[iVar2 * 0x2a + 0x10] =
               *(short *)(*(int *)(iVar6 + DAT_0005e7e8) + param_2 * 0x1a + 6);
          if (param_2 != -2) {
            strcpy((char *)(psVar5 + iVar2 * 0x2a + 0x11),
                   (char *)(param_2 * 0x2d + *(int *)(iVar6 + DAT_0005e7ec)));
          }
          dropValidCheck(param_1,iVar2);
          **(undefined1 **)(iVar6 + DAT_0005e7f0) = 1;
          return;
        }
        iVar2 = iVar2 + 1;
        psVar4 = psVar4 + 0x2a;
      } while (iVar2 != 0xf);
    }
    else {
      setDropItemForEquip(*(undefined4 *)(iVar6 + DAT_0005e7e4),param_2,0xffffffff,0xffffffff,
                          0xffffffff,param_3,param_4,1);
    }
  }
  return;
}

