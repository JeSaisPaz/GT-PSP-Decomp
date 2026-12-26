/* GT PSP EBOOT 0x00120b30 - leaf helper */
#include "p2r9s_b04_00.h"
void p2r9s_p2r9s_b04_00_00120b30(Arg0Object_720deb *object, u32 value2, u32 value3, s32 value4)
{
  LocalView_p2r9s_b04_00_00120b30_ptr *object_ptr;
  u32 *cursor;
  s32 offset;
  u32 *scan_ptr;
  u8 *object_bytes = (u8 *) object;
  (void) value2;
  scan_ptr = (void *) (&object->voidptr_118);
  cursor = (void *) (&object->voidptr_174);
  FUN_00121fe4(object, value2);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1fc0);
  FUN_001223ec(&object->voidptr_10);
  GT_STORE_P(object->ptr_10 , (void *) gen_tbl_004c21c0);
  FUN_001223ec(&object->voidptr_3c);
  GT_STORE_P(object->ptr_3c , (void *) gen_tbl_004c21c0);
  FUN_001223ec(&object->voidptr_68);
  GT_STORE_P(object->ptr_68 , (void *) gen_tbl_004c21c0);
  FUN_001223ec(&object->voidptr_94);
  GT_STORE_P(object->ptr_94 , (void *) gen_tbl_004c21c0);
  FUN_001223ec((Arg0Object_720deb *) (object_bytes + 192));
  GT_STORE_P(object->ptr_c0 , (void *) gen_tbl_004c21c0);
  FUN_001223ec((Arg0Object_720deb *) (object_bytes + 236));
  GT_STORE_P(object->ptr_ec , (void *) gen_tbl_004c21c0);
  FUN_3070_001223ec(scan_ptr);
  GT_STORE_P(object->ptr_118 , (void *) gen_tbl_004c2198);
  FUN_001223ec((Arg0Object_720deb *) (object_bytes + 324));
  GT_STORE_P(object->ptr_144 , (void *) gen_tbl_004c2150);
  FUN_3070_001223ec(cursor);
  GT_STORE_P(object->ptr_174 , (void *) gen_tbl_004c2198);
  FUN_001223ec((Arg0Object_720deb *) (object_bytes + 416));
  offset = 2;
  GT_STORE_P(object->ptr_1a0 , (void *) gen_tbl_004c2150);
  object_ptr = (LocalView_p2r9s_b04_00_00120b30_ptr *) (object_bytes + 480);
  do
  {
    offset = offset + (-1);
    FUN_1eba_00122398(object_ptr);
    object_ptr = (LocalView_p2r9s_b04_00_00120b30_ptr *) (((u8 *) object_ptr) + 44);
  }
  while (offset != (-1));
  object_ptr = (LocalView_p2r9s_b04_00_00120b30_ptr *) (object_bytes + 612);
  offset = 2;
  do
  {
    offset = offset + (-1);
    FUN_1eba_00122398(object_ptr);
    object_ptr = (LocalView_p2r9s_b04_00_00120b30_ptr *) (((u8 *) object_ptr) + 44);
  }
  while (offset != (-1));
  object->u32_8 = value3;
  object->u32_c = value4;
  FUN_00122488((Arg0Object_720deb *) (object_bytes + 16), gen_arrs32_004d9c60, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_720deb *) (object_bytes + 60), gen_arrs32_004d9c60, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_720deb *) (object_bytes + 192), gen_arrs32_004d9c60, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_720deb *) (object_bytes + 236), gen_arrs32_004d9c60, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  if (value4 == 2)
  {
    FUN_00122514(scan_ptr, gen_arru8_004d9c18, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    FUN_00122514(cursor, gen_arru8_004d9c18, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  }
  else
  {
    FUN_00122514(scan_ptr, gen_arru8_004d9c30, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    FUN_00122514(cursor, gen_arru8_004d9c30, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  }
  offset = 0;
  scan_ptr = (void *) (object_bytes + 0x264);
  cursor = (void *) (object_bytes + 0x1e0);
  object_ptr = (void *) object;
  do
  {
    offset = offset + 1;
    ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_00120b30_1, object_ptr->ptr_1e0)->voidptr_8))))(cursor, (u32) (__UINTPTR_TYPE__) gen_data_004d9c00, 1);
    cursor = cursor + 0xb;
    ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_00120b30_1, object_ptr->ptr_264)->voidptr_8))))(scan_ptr, (u32) (__UINTPTR_TYPE__) gen_data_004d9be8, 1);
    scan_ptr = scan_ptr + 0xb;
    object_ptr = (void *) (((u8 *) object_ptr) + 0x2c);
  }
  while (offset != 3);
  object->u32_1d0 = 0;
  object->u32_1dc = 0;
  object->u32_1d4 = 0;
  object->u32_1d8 = 0;
  return;
}
