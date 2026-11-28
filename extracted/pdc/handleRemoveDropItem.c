// handleRemoveDropItem @ 0005ee18

void handleRemoveDropItem(void)

{
  int iVar1;
  int extraout_r1;
  char *pcVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  int local_2c;
  
  iVar1 = getAutoLootState();
  iVar5 = DAT_0005eebc;
  pcVar2 = *(char **)(DAT_0005eeb8 + 0x5ee28);
  if (*pcVar2 != '\0') {
    iVar6 = 0;
    *pcVar2 = '\0';
    iVar5 = *(int *)(iVar5 + 0x5ee3a);
    local_2c = 0;
    do {
      psVar4 = (short *)(iVar6 + iVar5);
      if (*psVar4 != -1) {
        iVar3 = *(int *)(psVar4 + 0xc);
        *pcVar2 = '\x01';
        iVar3 = iVar3 + -1;
        *(int *)(psVar4 + 0xc) = iVar3;
        if (iVar1 != 0) {
          __aeabi_idivmod(iVar3,0x14);
          if (extraout_r1 == 0) {
            iVar3 = getDropItem(local_2c * 0x54 + iVar5,1);
            if (iVar3 != 0) {
              createParticleObject(*(undefined4 *)(psVar4 + 2),*(int *)(psVar4 + 4) + -0x12,1,1,0);
            }
            goto LAB_0005eea6;
          }
        }
        if (iVar3 < 0) {
          *(undefined2 *)(iVar5 + iVar6) = 0xffff;
          if (-1 < *(int *)(psVar4 + 0xe)) {
            freeParticleObjectUsingIndex();
            psVar4[0xe] = -1;
            psVar4[0xf] = -1;
          }
        }
      }
LAB_0005eea6:
      iVar6 = iVar6 + 0x54;
      local_2c = local_2c + 1;
    } while (iVar6 != DAT_0005eec0);
  }
  return;
}

