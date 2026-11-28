// __aeabi_unwind_cpp_pr0 @ 00080374

/* WARNING: Removing unreachable block (ram,0x0008001c) */
/* WARNING: Removing unreachable block (ram,0x00080064) */

undefined4 __aeabi_unwind_cpp_pr0(uint param_1,int param_2,undefined4 param_3)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  undefined4 uVar7;
  uint *puVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  uint uVar12;
  int iVar13;
  uint *puVar14;
  int local_38;
  int local_34;
  uint *local_30;
  undefined1 local_2c;
  undefined1 local_2b;
  
  local_30 = (uint *)(*(int **)(param_2 + 0x4c) + 1);
  uVar10 = param_1 & 3;
  local_34 = **(int **)(param_2 + 0x4c) << 8;
  local_2b = 0;
  local_2c = 3;
  puVar8 = local_30;
  if (uVar10 == 2) {
    puVar8 = *(uint **)(param_2 + 0x38);
  }
  if ((*(uint *)(param_2 + 0x50) & 1) == 0) {
    iVar6 = param_2 + 0x58;
    bVar11 = false;
LAB_000802f0:
    do {
      while( true ) {
        if (*puVar8 == 0) goto LAB_000802fc;
        uVar1 = *(ushort *)((int)puVar8 + 2);
        uVar12 = *puVar8;
        puVar5 = puVar8 + 1;
        uVar9 = (uVar1 & 0xfffffffe) + *(int *)(param_2 + 0x48);
        uVar3 = FUN_0007ff38(param_3,0xf);
        if (uVar3 < uVar9) {
          bVar2 = false;
        }
        else if (uVar3 < uVar9 + ((ushort)uVar12 & 0xfffffffe)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        uVar12 = (ushort)uVar12 & 1 | (uVar1 & 1) << 1;
        if (uVar12 != 1) break;
        if (uVar10 == 0) {
          if (bVar2) {
            uVar12 = puVar8[2];
            if (uVar12 == 0xfffffffe) {
              return 9;
            }
            local_38 = iVar6;
            if (uVar12 != 0xffffffff) {
              if (uVar12 == 0) {
                uVar7 = 0;
              }
              else {
                uVar7 = *(undefined4 *)((int)puVar5 + uVar12 + 4);
              }
              iVar4 = __cxa_type_match(param_2,uVar7,*puVar5 >> 0x1f,&local_38);
              if (iVar4 == 0) {
                local_38 = 0;
              }
            }
            if (local_38 != 0) {
LAB_00080230:
              uVar7 = FUN_0007ff38(param_3,0xd);
              *(int *)(param_2 + 0x24) = local_38;
              *(uint **)(param_2 + 0x28) = puVar5;
              *(undefined4 *)(param_2 + 0x20) = uVar7;
              return 6;
            }
          }
        }
        else {
          iVar13 = *(int *)(param_2 + 0x20);
          iVar4 = FUN_0007ff38(param_3,0xd);
          if ((iVar13 == iVar4) && (puVar5 == *(uint **)(param_2 + 0x28))) {
LAB_000802a8:
            uVar7 = FUN_0007fb30(puVar5);
            FUN_0007ffa4(param_3,0xf,uVar7);
            uVar7 = 0;
            goto LAB_00080348;
          }
        }
        puVar8 = puVar8 + 3;
      }
      if (uVar12 != 0) {
        if (uVar12 != 2) {
          return 9;
        }
        uVar12 = *puVar5 & 0x7fffffff;
        if (uVar10 == 0) {
          if ((bVar2) && ((param_1 & 8) == 0 || uVar12 == 0)) {
            uVar3 = 0;
            puVar14 = puVar5;
            while( true ) {
              if (uVar3 == uVar12) goto LAB_00080230;
              puVar14 = puVar14 + 1;
              uVar7 = 0;
              if (*puVar14 != 0) {
                uVar7 = *(undefined4 *)(*puVar14 + (int)puVar14);
              }
              local_38 = iVar6;
              iVar4 = __cxa_type_match(param_2,uVar7,0,&local_38);
              if (iVar4 != 0) break;
              uVar3 = uVar3 + 1;
            }
            if (uVar3 == uVar12) goto LAB_00080230;
          }
        }
        else {
          iVar13 = *(int *)(param_2 + 0x20);
          iVar4 = FUN_0007ff38(param_3,0xd);
          if ((iVar13 == iVar4) && (puVar5 == *(uint **)(param_2 + 0x28))) {
            *(undefined4 *)(param_2 + 0x30) = 4;
            *(uint *)(param_2 + 0x28) = uVar12;
            *(undefined4 *)(param_2 + 0x2c) = 0;
            *(uint **)(param_2 + 0x34) = puVar8 + 2;
            if (-1 < (int)*puVar5) {
              puVar5 = puVar5 + uVar12 + 1;
              goto LAB_000802a8;
            }
            bVar11 = true;
          }
        }
        if ((int)*puVar5 < 0) {
          puVar5 = puVar8 + 2;
        }
        puVar8 = puVar5 + uVar12 + 1;
        goto LAB_000802f0;
      }
      if (uVar10 == 0) {
        bVar2 = false;
      }
      puVar8 = puVar8 + 2;
    } while (!bVar2);
    FUN_0007fb30(puVar5);
    *(uint **)(param_2 + 0x38) = puVar8;
    iVar6 = __cxa_begin_cleanup(param_2);
    if (iVar6 == 0) {
      return 9;
    }
    uVar7 = 0xf;
  }
  else {
    bVar11 = false;
LAB_000802fc:
    iVar6 = __gnu_unwind_execute(param_3,&local_34);
    if (iVar6 != 0) {
      return 9;
    }
    if (!bVar11) {
      return 8;
    }
    uVar7 = FUN_0007ff38(param_3,0xf);
    FUN_0007ffa4(param_3,0xe,uVar7);
    uVar7 = 0xf;
  }
LAB_00080348:
  FUN_0007ffa4(param_3,uVar7);
  return 7;
}

