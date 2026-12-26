/* GT PSP EBOOT 0x004257c8 - leaf helper */
#include "p2_b16_01.h"
u32 gen_p2_b16_01_004257c8(Arg0Object_bec19f *value)
{
  Frame_004257c8 frame;
  void *aux_ptr;
  void *temp_ptr;
  FUN_00294c1c(frame.slot_20, 2);
  aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_1, frame.slot_20[0])->voidptr_14);
  if (aux_ptr != ((LocalView_p2_b16_01_NestedView_004257c8_2 *) (((u8 *) GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_2, value->ptr_14)) + 0x10)))
  {
    FUN_56a5_00257ad8(aux_ptr, GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_2, value->ptr_14)->u32_10);
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_1, frame.slot_20[0])->voidptr_14);
  }
  if (((void *) (((u8 *) aux_ptr) + 4)) != ((LocalView_p2_b16_01_NestedView_004257c8_2 *) (((u8 *) GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_2, value->ptr_14)) + 0x14)))
  {
    FUN_56a5_00257ad8((void *) (((u8 *) aux_ptr) + 4), GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_2, value->ptr_14)->u32_14);
  }
  if ((((void *) value) + 4) != frame.slot_20)
  {
    FUN_6c6e_00257ad8(((void *) value) + 4, GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_1, frame.slot_20[0]));
  }
  temp_ptr = thunk_FUN_0035b100(GT_LOAD_P(LocalView_p2_b16_01_NestedView_004257c8_2, value->ptr_14));
  GT_STORE_P(value->ptr_14 , temp_ptr);
  return FUN_002579ec(frame.slot_20);
}
