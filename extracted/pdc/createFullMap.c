// createFullMap @ 00049aa4

void createFullMap(void)

{
  short sVar1;
  short extraout_r1;
  short extraout_r1_00;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int local_30;
  short *local_2c;
  
  iVar7 = *(int *)(DAT_00049bc4 + 0x49ab0);
  iVar4 = *(char *)(iVar7 + DAT_00049bc8) * 0x12;
  iVar8 = 0;
  iVar5 = *(char *)(iVar7 + DAT_00049bcc) * 0x12;
  GRP_SetColor(0);
  GRP_FillBox(0,0,0x400,0x400,0,0);
  while( true ) {
    if (*(char *)(iVar7 + DAT_00049bcc) <= iVar8) break;
    local_2c = (short *)(iVar7 + (iVar8 + 0x518) * 2 + 6);
    for (local_30 = 0; local_30 < *(char *)(iVar7 + DAT_00049bc8); local_30 = local_30 + 1) {
      sVar1 = *local_2c;
      uVar6 = *(undefined4 *)(iVar7 + 4);
      __aeabi_idivmod((int)sVar1,10,local_2c,uVar6,uVar6);
      iVar2 = extraout_r1 * 0x12;
      sVar1 = __divsi3((int)sVar1,10);
      GL_DrawSubImageFull(local_30 * 0x12,iVar8 * 0x12,0x12,0x12,uVar6,iVar2,sVar1 * 0x12,0,0,iVar4,
                          iVar5);
      iVar2 = (int)*(short *)((int)local_2c + DAT_00049bd0);
      if (iVar2 + 1 != 0) {
        uVar6 = *(undefined4 *)(iVar7 + 8);
        __aeabi_idivmod(iVar2,10,iVar2 + 1,uVar6,uVar6);
        iVar3 = extraout_r1_00 * 0x12;
        sVar1 = __divsi3(iVar2,10);
        GL_DrawSubImageFull(local_30 * 0x12,iVar8 * 0x12,0x12,0x12,uVar6,iVar3,sVar1 * 0x12,0,0,
                            iVar4,iVar5);
      }
      local_2c = local_2c + 0x33;
    }
    iVar8 = iVar8 + 1;
  }
  clearMapTile(iVar7);
  return;
}

