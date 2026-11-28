// play2 @ 00068b64

void play2(void)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  
  iVar4 = DAT_00068c40 + 0x68b6e;
  if (**(char **)(iVar4 + DAT_00068c44) != '\0') {
    piVar3 = *(int **)(iVar4 + DAT_00068c48);
    if ((0 < *piVar3) && (**(char **)(iVar4 + DAT_00068c4c) == '\0')) {
      *piVar3 = *piVar3 + 1;
    }
    if (((0x14 < *piVar3) && (**(int **)(iVar4 + DAT_00068c50) == 2)) &&
       (**(byte **)(iVar4 + DAT_00068c54) - 1 < 2)) {
      if (**(byte **)(iVar4 + DAT_00068c54) == 2) {
        sVar1 = *(short *)(**(int **)(iVar4 + DAT_00068c58) * 2 + *(int *)(iVar4 + DAT_00068c5c));
        if ((ushort)(sVar1 - 0x6aU) < 2) {
          return;
        }
        if (sVar1 == 0x6e) {
          return;
        }
      }
      else {
        if (**(char **)(iVar4 + DAT_00068c60) != '\0') {
          return;
        }
        if (**(char **)(iVar4 + DAT_00068c64) != '\0') {
          return;
        }
      }
      iVar6 = *(int *)(iVar4 + DAT_00068c68);
      psVar5 = *(short **)(iVar4 + DAT_00068c6c);
      if ((*(short *)(iVar6 + *psVar5 * 0x24 + 0x12) != -1) &&
         (iVar2 = BGM_GetSoundNumber(), iVar2 < 0)) {
        play((int)*(short *)(iVar6 + *psVar5 * 0x24 + 0x12),1);
        **(undefined1 **)(iVar4 + DAT_00068c70) = 1;
      }
    }
  }
  if ((**(int **)(iVar4 + DAT_00068c74) != -1) && (**(int **)(iVar4 + DAT_00068c78) != 0)) {
    stop();
    **(undefined1 **)(iVar4 + DAT_00068c70) = 1;
  }
  return;
}

