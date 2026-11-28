// checkQuestItemNum @ 00073634

void checkQuestItemNum(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  short *psVar5;
  
  iVar4 = DAT_000736e4 + 0x73640;
  iVar2 = 0;
  sVar3 = 0;
  do {
    psVar5 = (short *)(iVar2 + *(int *)(iVar4 + DAT_000736e8));
    if (psVar5[1] == param_1) {
      if ((*(short *)(*psVar5 * 2 + *(int *)(iVar4 + DAT_000736ec)) == 2) &&
         (sVar1 = psVar5[2], param_2 <= sVar1)) {
        **(undefined2 **)(iVar4 + DAT_000736f0) = 2;
        **(undefined2 **)(iVar4 + DAT_000736f4) = 0x14;
        **(short **)(iVar4 + DAT_000736f8) = sVar3;
        **(undefined2 **)(iVar4 + DAT_000736fc) = (short)param_2;
        if (sVar1 <= param_2) {
          questEmoticonCheck(*(undefined4 *)(iVar4 + DAT_00073700));
        }
        goto LAB_000736a6;
      }
    }
    sVar3 = sVar3 + 1;
    iVar2 = iVar2 + 6;
    if (iVar2 == 0xe4) {
LAB_000736a6:
      if ((((ushort)(**(short **)(iVar4 + DAT_00073704) - 0x17U) < 2) ||
          (**(char **)(iVar4 + DAT_00073708) != '\0')) && (0 < **(short **)(iVar4 + DAT_000736f4)))
      {
        **(short **)(iVar4 + DAT_000736f4) = -1;
        if (**(char **)(iVar4 + DAT_00073708) != '\0') {
          **(char **)(iVar4 + DAT_00073708) = '\0';
        }
      }
      return;
    }
  } while( true );
}

