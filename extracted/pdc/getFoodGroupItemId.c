// getFoodGroupItemId @ 00073a44

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* getFoodGroupItemId() */

undefined8 getFoodGroupItemId(void)

{
  ushort uVar1;
  undefined4 in_r0;
  short sVar2;
  int iVar3;
  short sVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  
  uVar1 = *(ushort *)
           (*(int *)(DAT_00073b2c + 0x73a54) + **(short **)(DAT_00073b28 + 0x73a50) * 0x24 + 0xc);
  pcVar6 = *(char **)(DAT_00073b30 + 0x73a5e);
  sVar2 = 0;
  iVar3 = (int)(short)uVar1;
  pcVar5 = pcVar6;
  do {
    if (*pcVar5 == '\x12') {
      if (iVar3 - 1U < 0xf) {
        if ((uVar1 & 1) == 1) {
          if (pcVar5[2] == iVar3) {
LAB_00073aaa:
            sVar2 = sVar2 + 1;
          }
        }
        else if ((int)pcVar5[2] == iVar3 - 1U) goto LAB_00073aaa;
      }
      else {
        if (iVar3 < 0) goto LAB_00073b20;
        if (pcVar5[2] != -1) goto LAB_00073aaa;
      }
    }
    pcVar5 = pcVar5 + 9;
  } while (pcVar5 != pcVar6 + DAT_00073b34);
  if (sVar2 != 0) {
    iVar3 = getRandom((int)sVar2);
    sVar4 = 0;
    sVar2 = 0;
    do {
      if (*pcVar6 == '\x19') {
        uVar7 = (int)(short)uVar1 - 1;
        if (uVar7 < 0xf) {
          if ((uVar1 & 1) == 1) {
            if ((int)pcVar6[2] == (int)(short)uVar1) {
LAB_00073afe:
              sVar4 = sVar4 + 1;
            }
          }
          else if ((int)pcVar6[2] == uVar7) goto LAB_00073afe;
        }
        else if (pcVar6[2] != -1) goto LAB_00073afe;
        if (iVar3 + 1 == (int)sVar4) goto LAB_00073b22;
      }
      sVar2 = sVar2 + 1;
      pcVar6 = pcVar6 + 9;
    } while (sVar2 != 0x364);
  }
LAB_00073b20:
  sVar2 = (short)DAT_00073b38;
LAB_00073b22:
  return CONCAT44(in_r0,(int)sVar2);
}

