// GRP_Init @ 000797b4

void GRP_Init(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  int iVar10;
  int iVar11;
  
  isTouchScreenSupport();
  setTouchPhone();
  iVar6 = DAT_00079928;
  setViewType(2);
  iVar6 = iVar6 + 0x797ce;
  iVar8 = 0;
  **(undefined4 **)(iVar6 + DAT_0007992c) = 0;
  memset(*(void **)(iVar6 + DAT_00079930),0,0x24);
  GRP_SetBufferEffect(0,0,0,0,0,0,0xffffffff,0xffffffff,0xffffffff);
  memset(*(void **)(iVar6 + DAT_00079934),0,0x44);
  initUtil_LIB();
  iVar1 = 0;
  iVar10 = *(int *)(iVar6 + DAT_00079938);
  do {
    iVar4 = 0;
    iVar3 = iVar10;
    do {
      iVar5 = 0;
      iVar7 = iVar8;
      do {
        iVar11 = iVar4 + (iVar7 >> 5);
        *(int *)(iVar3 + iVar5) = iVar11;
        if (0x1f < iVar11) {
          *(undefined4 *)(iVar3 + iVar5) = 0x1f;
        }
        iVar5 = iVar5 + 4;
        iVar7 = iVar7 + iVar1;
      } while (iVar5 != 0x80);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x80;
    } while (iVar4 != 0x20);
    iVar8 = iVar8 + 0x20;
    iVar1 = iVar1 + -1;
    iVar10 = iVar10 + 0x1000;
  } while (iVar8 != 0x400);
  iVar10 = *(int *)(iVar6 + DAT_0007993c);
  iVar1 = 0;
  iVar8 = 0;
  do {
    iVar4 = 0;
    iVar3 = iVar10;
    do {
      iVar5 = 0;
      iVar7 = iVar1;
      do {
        iVar11 = iVar4 + (iVar7 >> 5);
        *(int *)(iVar3 + iVar5) = iVar11;
        if (0x3f < iVar11) {
          *(undefined4 *)(iVar3 + iVar5) = 0x3f;
        }
        iVar5 = iVar5 + 4;
        iVar7 = iVar7 + iVar8;
      } while (iVar5 != 0x80);
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x80;
    } while (iVar4 != 0x40);
    iVar1 = iVar1 + 0x20;
    iVar8 = iVar8 + -1;
    iVar10 = iVar10 + 0x2000;
  } while (iVar1 != 0x800);
  iVar8 = *(int *)(iVar6 + DAT_00079940);
  iVar1 = -0x1f;
  iVar10 = 0;
  do {
    iVar3 = 0;
    iVar4 = 0;
    iVar7 = iVar10 + DAT_0007994c;
    do {
      *(int *)(iVar8 + iVar3) = 0x1f - (iVar7 + iVar4 >> 5);
      iVar3 = iVar3 + 4;
      iVar4 = iVar4 + iVar1;
    } while (iVar3 != 0x80);
    iVar10 = iVar10 + -0x1f;
    iVar8 = iVar8 + 0x80;
    iVar1 = iVar1 + 1;
  } while (iVar10 != DAT_00079944);
  iVar8 = *(int *)(iVar6 + DAT_00079948);
  iVar1 = -0x3f;
  iVar10 = 0;
  do {
    iVar3 = 0;
    iVar4 = 0;
    iVar7 = iVar10 + DAT_00079954;
    do {
      *(int *)(iVar8 + iVar3) = 0x3f - (iVar7 + iVar4 >> 6);
      iVar3 = iVar3 + 4;
      iVar4 = iVar4 + iVar1;
    } while (iVar3 != 0x100);
    iVar10 = iVar10 + -0x3f;
    iVar8 = iVar8 + 0x100;
    iVar1 = iVar1 + 1;
  } while (iVar10 != DAT_00079950);
  iVar1 = 0;
  puVar9 = *(undefined4 **)(iVar6 + DAT_00079958);
  do {
    uVar2 = __divsi3(iVar1,0xff);
    iVar1 = iVar1 + 0x20;
    *puVar9 = uVar2;
    puVar9 = puVar9 + 1;
  } while (iVar1 != 0x2000);
  return;
}

