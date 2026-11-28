// checkCraftAlchemy @ 000383b0

undefined8 checkCraftAlchemy(undefined4 param_1,uint param_2)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  int local_20;
  uint local_1c;
  
  iVar7 = 0;
  local_20 = 0;
  iVar6 = DAT_00038490 + 0x383bc;
  local_1c = param_2;
  do {
    iVar4 = 1;
    cVar8 = '\0';
    while (iVar4 != 0) {
      uVar3 = (uint)cVar8;
      if ((uint)(uVar3 < 3) == (int)uVar3 >> 0x1f) break;
      iVar4 = *(int *)(iVar6 + DAT_00038494) + iVar7;
      if (cVar8 == '\0') {
        sVar1 = *(short *)(iVar4 + 2);
        local_1c = (uint)*(ushort *)(iVar4 + 4);
      }
      else if (uVar3 == 1) {
        sVar1 = *(short *)(iVar4 + 6);
        local_1c = (uint)*(ushort *)(iVar4 + 8);
      }
      else {
        sVar1 = *(short *)(iVar4 + 10);
        local_1c = (uint)*(ushort *)(iVar4 + 0xc);
      }
      iVar5 = (int)sVar1;
      iVar4 = 1;
      if (-1 < iVar5) {
        iVar4 = getItemInvenType(iVar5);
        if (iVar4 == 1) {
          uVar2 = *(undefined4 *)(iVar6 + DAT_000384a0);
          iVar4 = DAT_000384a4;
LAB_0003840e:
          sVar1 = getItemTotalCount(uVar2,(int)**(char **)(iVar6 + iVar4),iVar5);
        }
        else {
          if (iVar4 == 2) {
            uVar2 = *(undefined4 *)(iVar6 + DAT_000384a8);
            iVar4 = DAT_000384ac;
            goto LAB_0003840e;
          }
          if (iVar4 == 0) {
            uVar2 = *(undefined4 *)(iVar6 + DAT_00038498);
            iVar4 = DAT_0003849c;
            goto LAB_0003840e;
          }
          sVar1 = 0;
        }
        GRP_SetColor(0xff0000);
        iVar4 = (((int)sVar1 >> 0x1f) - ((int)(short)local_1c >> 0x1f)) +
                (uint)((uint)(int)(short)local_1c <= (uint)(int)sVar1);
      }
      cVar8 = cVar8 + '\x01';
    }
    iVar7 = iVar7 + 0xe;
    cVar8 = *(char *)(*(int *)(iVar6 + DAT_000384b4) + local_20);
    *(byte *)(*(int *)(iVar6 + DAT_000384b8) + local_20) =
         (byte)iVar4 &
         -(((char)((int)**(uint **)(iVar6 + DAT_000384b0) >> 0x1f) - (cVar8 >> 7)) +
          ((uint)(int)cVar8 <= **(uint **)(iVar6 + DAT_000384b0)));
    local_20 = local_20 + 1;
    if (local_20 == 0x22) {
      return CONCAT44(local_1c,0x22);
    }
  } while( true );
}

