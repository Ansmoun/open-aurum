// calculTextImage @ 000723c4

void calculTextImage(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                    undefined1 param_5)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  size_t sVar7;
  undefined4 uVar8;
  int extraout_r1;
  int iVar9;
  undefined4 *puVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  undefined4 *puVar14;
  int iVar15;
  undefined1 uStack00000000;
  int aiStack_7ffffffc [536870906];
  
  iVar6 = DAT_000724a4;
  iVar2 = DAT_000724a4 + 0x7fffffe8;
  iVar3 = DAT_000724a4 + 0x7fffffe8;
  iVar4 = DAT_000724a4 + 0x7fffffe8;
  iVar5 = DAT_000724a4 + 0x7fffffe8;
  iVar12 = DAT_000724a8 + 0x723d2;
  *(undefined4 *)((int)aiStack_7ffffffc + DAT_000724a4 + 0x7fffffec) = param_3;
  *(undefined4 *)((int)aiStack_7ffffffc + DAT_000724a4 + 0x7ffffff4) = param_2;
  *(char **)((int)aiStack_7ffffffc + DAT_000724a4 + 0x7fffffe8) = param_1;
  puVar14 = *(undefined4 **)(iVar12 + DAT_000724ac);
  iVar15 = 0;
  *(undefined4 *)((int)register0x00000054 + DAT_000724a4 + 0x400) = *puVar14;
  sVar7 = strlen(param_1);
  *(size_t *)((int)aiStack_7ffffffc + iVar6 + 0x7ffffff0) = sVar7;
  uVar8 = *(undefined4 *)((int)aiStack_7ffffffc + iVar6 + 0x7fffffec);
  **(undefined4 **)(iVar12 + DAT_000724b0) = 0;
  puVar10 = *(undefined4 **)(iVar12 + DAT_000724b4);
  uVar8 = __divsi3(uVar8,0xf);
  iVar13 = DAT_000724b8;
  *puVar10 = uVar8;
  piVar11 = *(int **)(iVar12 + iVar13);
  __aeabi_idivmod(*(undefined4 *)((int)aiStack_7ffffffc + iVar6 + 0x7fffffec),0xf);
  iVar13 = DAT_000724bc;
  *piVar11 = extraout_r1 >> 1;
  piVar11 = *(int **)(iVar12 + iVar13);
  *(undefined4 **)((int)aiStack_7ffffffc + iVar6 + 0x7fffffec) = puVar14;
  iVar13 = 0;
  *piVar11 = 0;
  do {
    strncpy(&param_5 + iVar6,(char *)(*(int *)((int)aiStack_7ffffffc + iVar2) + iVar15),
            iVar13 - iVar15);
    (&param_5 + iVar6)[iVar13 - iVar15] = 0;
    iVar12 = GL_GetStringWidth(&param_5 + iVar6,2,1);
    iVar9 = 2;
    if ((*(int *)((int)aiStack_7ffffffc + iVar6 + 0x7ffffff4) < iVar12) ||
       (iVar9 = 1, *(int *)((int)aiStack_7ffffffc + iVar6 + 0x7ffffff0) <= iVar13)) {
LAB_00072450:
      *piVar11 = *piVar11 + 1;
      if (iVar9 == 1) {
LAB_0007248a:
        if (*(int *)((int)register0x00000054 + iVar6 + 0x400) !=
            **(int **)((int)aiStack_7ffffffc + iVar6 + 0x7fffffec)) {
                    /* WARNING: Subroutine does not return */
          __stack_chk_fail();
        }
        return;
      }
      while( true ) {
        if (*(int *)((int)aiStack_7ffffffc + iVar6 + 0x7ffffff0) <= iVar13) goto LAB_0007248a;
        cVar1 = *(char *)(*(int *)((int)aiStack_7ffffffc + iVar4) + iVar13);
        if ((cVar1 != '\n') && (cVar1 != ' ')) break;
        iVar13 = iVar13 + 1;
      }
      iVar15 = iVar13;
    }
    else if (*(char *)(*(int *)((int)aiStack_7ffffffc + iVar3) + iVar13) == '\n') {
      iVar9 = 3;
      goto LAB_00072450;
    }
    iVar13 = iVar13 + (uint)((byte)(*(char *)(*(int *)((int)aiStack_7ffffffc + iVar5) + iVar13) +
                                   0x50U) < 0x19) + 1;
  } while( true );
}

