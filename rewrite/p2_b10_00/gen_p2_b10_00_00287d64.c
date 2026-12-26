/* GT PSP EBOOT 0x00287d64 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_00287d64(Arg0Object_9d7e0a *object)
{
  Frame_00287d64 frame;
  s32 state;
  s32 *aux_ptr;
  s32 *temp_ptr;
  s32 *call_ptr;
  LocalView_p2_b10_00_00287d64_ptr4 *object_ptr;
  LocalView_p2_b10_00_00287d64_ptr5 *item_ptr;
  FnPtr_00287d64_ptr6 word;
  GT_PTR32(s32) *data_ptr;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00287d64_ptr6, GT_LOAD_P(Vtable_00287d64_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_11c, gen_str_004adc58, frame.slot_11f);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00287d1c));
  FUN_c4f7_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00286f5c));
  FUN_003838e8(object, gen_str_004adc60, gen_code_002869c8, gen_code_002869c8);
  object_ptr = (void *) gen_tbl_0048b648;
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
  while (((void *) object_ptr) != ((void *) gen_arru8ptr_0048b738));
  item_ptr = (LocalView_p2_b10_00_00287d64_ptr5 *) (((u8 *) frame.slot_118) + 4);
  if (GT_LOAD_P(LocalView_p2_b10_00_00287d64_ptr5, frame.slot_118[0])->u32_0 != gen_data_004f2fdc)
  {
    data_ptr = (void *) frame.slot_118;
    do
    {
      data_ptr = (GT_PTR32(s32) *) (((u8 *) data_ptr) + 12);
      FUN_004269e8(object, GT_LOAD_P(LocalView_p2_b10_00_00287d64_ptr5, frame.slot_118[0]), item_ptr);
      GT_STORE_P(frame.slot_118[0] , (void *) (GT_LOAD_P(s32, *data_ptr)));
      item_ptr = (void *) (&item_ptr->ptr_c);
    }
    while (gen_data_004f2fdc != GT_LOAD_P(LocalView_p2_b10_00_00287d64_ptr5, frame.slot_118[0])->u32_0);
  }
  return;
}
