// updateDrawWar @ 0005eec4

void updateDrawWar(void)

{
  byte *pbVar1;
  byte bVar2;
  short sVar3;
  int *piVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  uint uVar8;
  int iVar9;
  undefined4 *puVar10;
  int iVar11;
  int *local_20;
  
  iVar9 = DAT_0005f03c + 0x5eed0;
  piVar4 = *(int **)(iVar9 + DAT_0005f040);
  iVar11 = 0;
  local_20 = piVar4;
  do {
    iVar5 = *local_20;
    if (iVar5 < 0x1e) {
      *local_20 = iVar5 + 1;
    }
    else if (iVar5 == 0x1e) {
      pcVar6 = *(char **)(iVar9 + DAT_0005f044);
      if (iVar11 == 0) {
        pcVar7 = pcVar6 + 0x32;
        if (*pcVar7 == '\0') {
          iVar5 = *piVar4;
          *pcVar6 = '\0';
          *piVar4 = iVar5 + 1;
        }
        else {
          strcpy(pcVar6,pcVar7);
          puVar10 = *(undefined4 **)(iVar9 + DAT_0005f048);
          pcVar6 = pcVar6 + 100;
          *puVar10 = puVar10[1];
          iVar5 = piVar4[1];
          *piVar4 = iVar5;
          if (*pcVar6 != '\0') {
            strcpy(pcVar7,pcVar6);
            puVar10[1] = puVar10[2];
            iVar5 = piVar4[2];
            *pcVar6 = '\0';
            piVar4[1] = iVar5;
            goto LAB_0005ef82;
          }
          *pcVar7 = '\0';
LAB_0005ef5a:
          piVar4[1] = iVar5 + 1;
        }
      }
      else {
        if (iVar11 == 1) {
          pcVar7 = pcVar6 + 100;
          if (*pcVar7 == '\0') {
            pcVar6[0x32] = '\0';
            iVar5 = piVar4[1];
            goto LAB_0005ef5a;
          }
          strcpy(pcVar6 + 0x32,pcVar7);
          *(undefined4 *)(*(int *)(iVar9 + DAT_0005f048) + 4) =
               *(undefined4 *)(*(int *)(iVar9 + DAT_0005f048) + 8);
          iVar5 = piVar4[2];
          *pcVar7 = '\0';
          piVar4[1] = iVar5;
        }
        else {
          pcVar6[100] = '\0';
          iVar5 = piVar4[2];
        }
LAB_0005ef82:
        piVar4[2] = iVar5 + 1;
      }
    }
    iVar11 = iVar11 + 1;
    local_20 = local_20 + 1;
    if (iVar11 == 3) {
      pbVar1 = *(byte **)(iVar9 + DAT_0005f04c);
      if (*pbVar1 < 0x80) {
        bVar2 = **(byte **)(iVar9 + DAT_0005f050) - 1;
        **(byte **)(iVar9 + DAT_0005f050) = bVar2;
        if ((int)((uint)bVar2 * 0x1000000) < 1) {
          *pbVar1 = 0xff;
        }
      }
      handleRemoveDropItem();
      updateShake();
      iVar11 = DAT_0005f058;
      sVar3 = **(short **)(iVar9 + DAT_0005f054);
      if (0 < sVar3) {
        sVar3 = sVar3 + -1;
        **(short **)(iVar9 + DAT_0005f054) = sVar3;
        if ((*(short *)(**(int **)(iVar9 + iVar11) + 0x90) == 2) && (sVar3 == 5)) {
          putEvent(*(undefined4 *)(iVar9 + DAT_0005f05c),2,0xd,0,0);
        }
      }
      bVar2 = **(byte **)(iVar9 + DAT_0005f060);
      if (bVar2 != 0 && -1 < (int)((uint)bVar2 * 0x1000000)) {
        **(byte **)(iVar9 + DAT_0005f060) = bVar2 - 1;
      }
      sVar3 = **(short **)(iVar9 + DAT_0005f064);
      if (0 < sVar3) {
        **(short **)(iVar9 + DAT_0005f064) = sVar3 + -1;
      }
      uVar8 = (uint)**(byte **)(iVar9 + DAT_0005f068);
      if ((uVar8 != 0 && -1 < (int)(uVar8 * 0x1000000)) &&
         (**(byte **)(iVar9 + DAT_0005f068) = (byte)(uVar8 - 1), (uVar8 - 1 & 0xff) == 0)) {
        **(undefined2 **)(iVar9 + DAT_0005f06c) = 0xffff;
      }
      return;
    }
  } while( true );
}

