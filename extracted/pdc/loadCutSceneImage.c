// loadCutSceneImage @ 000570c0

void loadCutSceneImage(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = DAT_000571a0 + 0x570ca;
  if (**(short **)(iVar1 + DAT_000571a4) == 0) {
    piVar2 = *(int **)(iVar1 + DAT_000571a8);
    if (*piVar2 == 0) {
      createImage(piVar2,DAT_000571ac + 0x570ea);
    }
    if (piVar2[1] == 0) {
      createImage(piVar2 + 1,DAT_000571b0 + 0x570fa);
    }
    if (piVar2[2] == 0) {
      createImage(piVar2 + 2,DAT_000571b4 + 0x5710c);
    }
    if (piVar2[3] == 0) {
      createImage(piVar2 + 3,DAT_000571b8 + 0x5711e);
    }
    if (piVar2[4] == 0) {
      createImage(piVar2 + 4,DAT_000571bc + 0x57130);
    }
    if (piVar2[5] != 0) {
      return;
    }
    piVar2 = piVar2 + 5;
    iVar1 = DAT_000571c0 + 0x57142;
  }
  else {
    if (**(short **)(iVar1 + DAT_000571a4) != 1) {
      return;
    }
    piVar2 = *(int **)(iVar1 + DAT_000571a8);
    if (*piVar2 == 0) {
      createImage(piVar2,DAT_000571c4 + 0x57154);
    }
    if (piVar2[1] == 0) {
      createImage(piVar2 + 1,DAT_000571c8 + 0x57164);
    }
    if (piVar2[2] == 0) {
      createImage(piVar2 + 2,DAT_000571cc + 0x57176);
    }
    if (piVar2[3] == 0) {
      createImage(piVar2 + 3,DAT_000571d0 + 0x57188);
    }
    if (piVar2[4] != 0) {
      return;
    }
    piVar2 = piVar2 + 3;
    iVar1 = DAT_000571d4 + 0x5719a;
  }
  createImage(piVar2,iVar1);
  return;
}

