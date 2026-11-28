// cutSceneKey @ 00057244

void cutSceneKey(void)

{
  if ((**(char **)(cutSceneKey + DAT_00057268 + 6) != '\0') &&
     (**(int **)(DAT_0005726c + 0x57256) == 0x23)) {
    **(undefined1 **)(DAT_00057270 + 0x57264) = 1;
  }
  return;
}

