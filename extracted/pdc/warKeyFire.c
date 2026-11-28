// warKeyFire @ 0005796c

void warKeyFire(void)

{
  int iVar1;
  
  iVar1 = DAT_000579c4 + 0x57974;
  if ((((*(char *)(**(int **)(iVar1 + DAT_000579c8) + 0x96) != '\x04') &&
       (-1 < **(char **)(iVar1 + DAT_000579cc))) && (**(short **)(iVar1 + DAT_000579d0) < 0)) &&
     ((**(char **)(iVar1 + DAT_000579cc) != '\x02' ||
      ((**(char **)(iVar1 + DAT_000579d4) != '\x01' &&
       ((*(char **)(iVar1 + DAT_000579d4))[0x24] != '\x01')))))) {
    **(undefined1 **)(iVar1 + DAT_000579d8) = 1;
    **(undefined1 **)(iVar1 + DAT_000579dc) = 0;
  }
  return;
}

