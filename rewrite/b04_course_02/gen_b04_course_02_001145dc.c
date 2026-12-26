/* GT PSP EBOOT 0x001145dc - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001145dc(Arg0Object_05ab72 *object)
{
  LocalView_b04_course_02_001145dc_tmp *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_8);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c18e0);
  if (object_ptr != 0)
  {
    GT_STORE_P(object_ptr->ptr_2174 , gen_tbl_004c1950);
    GT_STORE_P(object_ptr->ptr_216c , gen_tbl_004be760);
    GT_STORE_P(object_ptr->ptr_2164 , gen_tbl_004c1978);
    GT_STORE_P(object_ptr->ptr_2160 , gen_tbl_004bb428);
    GT_STORE_P(object_ptr->ptr_2010 , gen_tbl_004c1990);
    FUN_00121ae4(&object_ptr->voidptr_2010);
    FUN_00121b48(((void *) object_ptr) + 0x1fd4);
    FUN_001186b0(((void *) object_ptr) + 0x1d30);
    FUN_00116724(((void *) object_ptr) + 0x1b20, 0, 0, 0.0f);
    GT_STORE_P(object_ptr->ptr_1920 , gen_tbl_004c1b40);
    FUN_00121ff8(&object_ptr->voidptr_1920);
    GT_STORE_P(object_ptr->ptr_1720 , gen_tbl_004c2020);
    FUN_00121ff8(&object_ptr->voidptr_1720);
    GT_STORE_P(object_ptr->ptr_1520 , gen_tbl_004c19d0);
    FUN_00121ff8((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0x1520));
    GT_STORE_P(object_ptr->ptr_1320 , gen_tbl_004c1a28);
    FUN_00121ff8((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0x1320));
    FUN_00116344((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0xf00), 0, 0, 0.0f);
    GT_STORE_P(object_ptr->ptr_d00 , gen_tbl_004c1d18);
    FUN_00121ff8((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0xd00));
    FUN_001165b8((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0xb00), 0, 0, 0.0f);
    FUN_001164c4((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0x900));
    FUN_00116344((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0x4e0), 0, 0, 0.0f);
    FUN_00118588((LocalView_b04_course_02_001145dc_tmp *) (((u8 *) object_ptr) + 0x290));
    FUN_0011bde8(object_ptr);
    FUN_00360654(object_ptr);
    object->u32_8 = 0;
  }
  GT_STORE_P(object->ptr_1c , gen_tbl_004c1a80);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1a98);
  object->u32_c = 0;
  FUN_00360654(object);
  return;
}
