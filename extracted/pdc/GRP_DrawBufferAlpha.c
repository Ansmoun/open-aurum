// GRP_DrawBufferAlpha @ 0007a730

void GRP_DrawBufferAlpha(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  int local_34;
  
  iVar8 = DAT_0007a908 + 0x7a73c;
  pcVar9 = *(char **)(iVar8 + DAT_0007a90c);
  *pcVar9 = '\0';
  iVar1 = GRP_GetAlpha();
  *(int *)(pcVar9 + 4) = iVar1;
  *(int *)(pcVar9 + 8) = 0x20 - iVar1;
  uVar2 = GRP_GetTransparentColor();
  local_34 = 0;
  if (*pcVar9 == '\0') {
    for (iVar1 = 0; iVar1 < *(int *)(pcVar9 + 0x10); iVar1 = iVar1 + 1) {
      iVar4 = *(int *)(pcVar9 + 0x2c);
      iVar10 = *(int *)(pcVar9 + 0x30);
      for (iVar3 = 0; iVar3 < *(int *)(pcVar9 + 0xc); iVar3 = iVar3 + 1) {
        uVar5 = (uint)**(ushort **)(pcVar9 + 0x2c);
        if (uVar5 != uVar2) {
          **(ushort **)(pcVar9 + 0x30) =
               (ushort)((**(ushort **)(pcVar9 + 0x30) & 0x7e0) * *(int *)(pcVar9 + 8) +
                        *(int *)(pcVar9 + 4) * (uVar5 & 0x7e0) >> 5) & 0x7e0 |
               (ushort)(*(int *)(pcVar9 + 8) * (**(ushort **)(pcVar9 + 0x30) & DAT_0007a918) +
                        *(int *)(pcVar9 + 4) * (uVar5 & DAT_0007a918) >> 5) & (ushort)DAT_0007a91c;
        }
        *(int *)(pcVar9 + 0x2c) = *(int *)(pcVar9 + 0x2c) + *(int *)(pcVar9 + 0x3c) * 2;
        *(int *)(pcVar9 + 0x30) = *(int *)(pcVar9 + 0x30) + 2;
      }
      *(int *)(pcVar9 + 0x2c) = iVar4 + *(int *)(pcVar9 + 0x40) * 2;
      *(int *)(pcVar9 + 0x30) = iVar10 + **(int **)(iVar8 + DAT_0007a920) * 2;
    }
  }
  else {
    for (; local_34 < *(int *)(pcVar9 + 0x10); local_34 = local_34 + 1) {
      iVar1 = *(int *)(pcVar9 + 0x2c);
      iVar4 = *(int *)(pcVar9 + 0x30);
      for (iVar3 = 0; iVar3 < *(int *)(pcVar9 + 0xc); iVar3 = iVar3 + 1) {
        uVar5 = (uint)**(ushort **)(pcVar9 + 0x2c);
        if (uVar5 != uVar2) {
          uVar7 = (uint)(**(ushort **)(pcVar9 + 0x2c) >> 0xb);
          uVar6 = (uint)**(ushort **)(pcVar9 + 0x30);
          uVar5 = *(uint *)((((uVar6 & 0x1f) * 0x20 + (uVar5 & 0x1f)) * 0x20 + uVar7) * 4 +
                           *(int *)(iVar8 + DAT_0007a910)) |
                  *(int *)((uint)(**(ushort **)(pcVar9 + 0x30) >> 0xb) * 0x1000 + uVar7 * 0x84 +
                          *(int *)(iVar8 + DAT_0007a910)) << 0xb |
                  *(int *)(((((int)(uVar5 & 0x7e0) >> 5) + (uVar6 & 0x7e0) * 2) * 0x20 + uVar7) * 4
                          + *(int *)(iVar8 + DAT_0007a914)) << 5;
          **(ushort **)(pcVar9 + 0x30) =
               (ushort)(*(int *)(pcVar9 + 4) * (uVar5 & 0xffff & DAT_0007a918) +
                        *(int *)(pcVar9 + 8) * (uVar6 & DAT_0007a918) >> 5) & (ushort)DAT_0007a91c |
               (ushort)((uVar6 & 0x7e0) * *(int *)(pcVar9 + 8) +
                        (uVar5 & 0x7e0) * *(int *)(pcVar9 + 4) >> 5) & 0x7e0;
        }
        *(int *)(pcVar9 + 0x2c) = *(int *)(pcVar9 + 0x2c) + *(int *)(pcVar9 + 0x3c) * 2;
        *(int *)(pcVar9 + 0x30) = *(int *)(pcVar9 + 0x30) + 2;
      }
      *(int *)(pcVar9 + 0x2c) = iVar1 + *(int *)(pcVar9 + 0x40) * 2;
      *(int *)(pcVar9 + 0x30) = iVar4 + **(int **)(iVar8 + DAT_0007a920) * 2;
    }
  }
  GRP_SetAlpha(0xff);
  return;
}

