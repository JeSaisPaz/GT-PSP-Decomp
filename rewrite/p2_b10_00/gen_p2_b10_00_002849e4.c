/* GT PSP EBOOT 0x002849e4 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_002849e4(Arg0Object_f98b99 *object)
{
  Frame_002849e4 frame;
  s32 state;
  s32 *aux_ptr;
  s32 *temp_ptr;
  s32 *call_ptr;
  LocalView_p2_b10_00_002849e4_ptr4 *object_ptr;
  LocalView_p2_b10_00_002849e4_ptr5 *item_ptr;
  FnPtr_002849e4_ptr6 word;
  GT_PTR32(s32) *data_ptr;
  s32 status;
  word = GT_LOAD_FN(FnPtr_002849e4_ptr6, GT_LOAD_P(Vtable_002849e4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_11c, gen_str_004ad9cc, frame.slot_11f);
  (*word)(object, &frame.slot_11c);
  if (((GT_LOAD_P(u8, frame.slot_11c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_11c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_11c) + (-0xc), &frame.slot_120);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_b23f_0038450c(object, gen_arru8_004f2f14, gen_code_002849a0);
  FUN_c4f7_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00283dc4));
  FUN_003838e8(object, gen_str_004ad9d4, gen_code_0028381c, gen_code_0028381c);
  object_ptr = (void *) gen_tbl_0048b518;
  item_ptr = (void *) frame.slot_118;
  do
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
    temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
    call_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
    GT_STORE_P(item_ptr->ptr_0 , GT_LOAD_P(void, object_ptr->voidptr_0));
    object_ptr = ((void *) object_ptr) + 0x10;
    GT_STORE_P(item_ptr->ptr_4 , aux_ptr);
    GT_STORE_P(item_ptr->ptr_8 , temp_ptr);
    GT_STORE_P(item_ptr->ptr_c , (void *) call_ptr);
    item_ptr = ((void *) item_ptr) + 0x10;
  }
  while (((void *) object_ptr) != ((void *) gen_arru8ptr_0048b608));
  item_ptr = (LocalView_p2_b10_00_002849e4_ptr5 *) (((u8 *) frame.slot_118) + 4);
  if (GT_LOAD_P(LocalView_p2_b10_00_002849e4_ptr5, frame.slot_118[0])->u32_0 != gen_data_004f2fdc)
  {
    data_ptr = (void *) frame.slot_118;
    do
    {
      data_ptr = (GT_PTR32(s32) *) (((u8 *) data_ptr) + 12);
      FUN_004267b8(object, GT_LOAD_P(LocalView_p2_b10_00_002849e4_ptr5, frame.slot_118[0]), item_ptr);
      GT_STORE_P(frame.slot_118[0] , (void *) (GT_LOAD_P(s32, *data_ptr)));
      item_ptr = (void *) (&item_ptr->ptr_c);
    }
    while (gen_data_004f2fdc != GT_LOAD_P(LocalView_p2_b10_00_002849e4_ptr5, frame.slot_118[0])->u32_0);
  }
  return;
}
