// getNewWeaponOpenCashBox @ 00074efc

void getNewWeaponOpenCashBox(void)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar3 = DAT_00074f60 + 0x74f06;
  cVar1 = **(char **)(iVar3 + DAT_00074f64);
  if (cVar1 == '\x01') {
    uVar2 = 3;
    puVar4 = *(undefined4 **)(iVar3 + DAT_00074f68);
    *puVar4 = 4;
    puVar4[1] = 5;
    puVar4[2] = 6;
  }
  else if (cVar1 == '\x02') {
    puVar4 = *(undefined4 **)(iVar3 + DAT_00074f68);
    *puVar4 = 7;
    puVar4[1] = 8;
    uVar2 = 2;
  }
  else {
    if (cVar1 != '\0') {
      uVar2 = 0;
      goto LAB_00074f5a;
    }
    puVar4 = *(undefined4 **)(iVar3 + DAT_00074f68);
    puVar4[1] = 1;
    puVar4[2] = 2;
    *puVar4 = 0;
    puVar4[3] = 3;
    uVar2 = 4;
  }
  iVar3 = getRandom(uVar2);
  uVar2 = puVar4[iVar3];
LAB_00074f5a:
  getNewItem(uVar2);
  return;
}

