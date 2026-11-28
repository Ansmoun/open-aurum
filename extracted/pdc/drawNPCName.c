// drawNPCName @ 00057eb0

void drawNPCName(char *param_1)

{
  char cVar1;
  short sVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  char *__dest;
  int iVar10;
  char *pcVar11;
  int local_38;
  
  iVar9 = DAT_000580e4 + 0x57ebc;
  pcVar11 = (char *)**(undefined4 **)(iVar9 + DAT_000580e8);
  if (((param_1 != (char *)0x0) && (*(short *)(param_1 + 0xa6) == 2)) &&
     (sVar2 = *(short *)(param_1 + 2),
     *(short *)(*(int *)(iVar9 + DAT_000580ec) + sVar2 * 0x1a + 0x12) == 1)) {
    iVar4 = withinRange((int)*(short *)(param_1 + 0x92),(int)*(short *)(param_1 + 0x94),
                        (int)*(short *)(pcVar11 + 0x92),(int)*(short *)(pcVar11 + 0x94));
    if (iVar4 < 0x1901) {
      __dest = *(char **)(iVar9 + DAT_000580f0);
      strcpy(__dest,(char *)(sVar2 * 0x39 + *(int *)(iVar9 + DAT_000580f4)));
      iVar4 = getImageStringLength(__dest);
      local_38 = 0;
      iVar8 = *(int *)(iVar9 + DAT_000580f8);
      do {
        sVar2 = *(short *)(param_1 + 0x94);
        cVar1 = *(char *)(iVar8 + local_38 * 4 + 1);
        iVar5 = cPtO((int)*(short *)(param_1 + 0x92) + *(char *)(local_38 * 4 + iVar8) * 0x12);
        iVar6 = cPtO((int)sVar2 + cVar1 * 0x12);
        if (((-1 < iVar6) && (-1 < iVar5)) &&
           ((iVar10 = *(int *)(iVar9 + DAT_000580fc), iVar5 < *(char *)(iVar10 + DAT_00058100) &&
            ((iVar6 < *(char *)(iVar10 + DAT_00058104) &&
             (*(char *)(iVar10 + iVar5 * 0x33 + iVar6 + DAT_00058108 + 4) == *pcVar11)))))) {
          sVar2 = *(short *)(pcVar11 + 0x94);
          cVar1 = *(char *)(iVar8 + pcVar11[0x97] * 2 + 1);
          iVar5 = cPtO((int)*(short *)(pcVar11 + 0x92) + *(char *)(pcVar11[0x97] * 2 + iVar8) * 0x12
                      );
          iVar6 = cPtO((int)sVar2 + cVar1 * 0x12);
          if ((-1 < iVar6) &&
             ((((-1 < iVar5 && (iVar5 < *(char *)(iVar10 + DAT_00058100))) &&
               (iVar6 < *(char *)(iVar10 + DAT_00058104))) &&
              (*(char *)(iVar10 + iVar5 * 0x33 + iVar6 + DAT_00058108 + 4) == *param_1)))) {
            bVar3 = true;
            goto LAB_00058046;
          }
        }
        local_38 = local_38 + 1;
      } while (local_38 != 4);
      bVar3 = false;
LAB_00058046:
      iVar8 = DAT_00058110;
      iVar6 = *(int *)(iVar9 + DAT_000580fc);
      iVar9 = (int)*(short *)(param_1 + 0x92) - (int)*(short *)(iVar6 + DAT_0005810c);
      iVar5 = (int)*(short *)(param_1 + 0x94) - (int)*(short *)(iVar6 + DAT_00058110);
      GRP_SetAlpha(0x99);
      GRP_SetColor(0);
      GRP_FillBox(iVar9,iVar5,iVar4 + 10,0x12,4,2);
      if (bVar3) {
        uVar7 = DAT_00058114;
      }
      else {
        uVar7 = DAT_00058118;
      }
      GRP_SetColor(uVar7);
      GRP_DrawBox(iVar9,iVar5,iVar4 + 8,0x10,4,2);
      iVar9 = DAT_0005810c;
      if (bVar3) {
        uVar7 = DAT_0005811c;
      }
      else {
        uVar7 = DAT_00058120;
      }
      GRP_SetColor(uVar7);
      GL_DrawString(__dest,(int)*(short *)(param_1 + 0x92) - (int)*(short *)(iVar6 + iVar9),
                    ((int)*(short *)(param_1 + 0x94) - (int)*(short *)(iVar6 + iVar8)) + -1,4);
    }
  }
  return;
}

