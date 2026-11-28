// sortAllItemInven @ 00075b78

void sortAllItemInven(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00075bd4 + 0x75b80;
  if (param_1 != 0) {
    sortItemInven(*(undefined4 *)(iVar1 + DAT_00075bd8),(int)**(char **)(iVar1 + DAT_00075bdc),0x40,
                  3);
  }
  sortItemInven(*(undefined4 *)(iVar1 + DAT_00075be0),(int)**(char **)(iVar1 + DAT_00075be4),0x70,0)
  ;
  sortItemInven(*(undefined4 *)(iVar1 + DAT_00075be8),(int)**(char **)(iVar1 + DAT_00075bec),0x20,1)
  ;
  sortItemInven(*(undefined4 *)(iVar1 + DAT_00075bf0),(int)**(char **)(iVar1 + DAT_00075bf4),0x60,2)
  ;
  return;
}

