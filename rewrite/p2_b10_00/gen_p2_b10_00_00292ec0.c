/* GT PSP EBOOT 0x00292ec0 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_00292ec0(Arg0Object_a9bc90 *object)
{
  Frame_00292ec0 frame;
  GT_PTR32(u8) *aux_ptr;
  s32 state;
  s32 *temp_ptr;
  s32 *call_ptr;
  s32 *data_ptr;
  LocalView_p2_b10_00_00292ec0_ptr5 *object_ptr;
  GT_PTR32(s32) *work_ptr;
  FnPtr_00292ec0_ptr7 word;
  LocalView_p2_b10_00_00292ec0_ptr8 *item_ptr;
  s32 status;
  word = GT_LOAD_FN(FnPtr_00292ec0_ptr7, GT_LOAD_P(Vtable_00292ec0_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_15c, gen_arru8_004ae250, frame.slot_15f);
  (*word)(object, &frame.slot_15c);
  if (((GT_LOAD_P(u8, frame.slot_15c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_15c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_15c) + (-0xc), &frame.slot_160);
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
  FUN_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00292280));
  FUN_c4f7_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00291f7c));
  FUN_003838e8(object, gen_str_004ae258, gen_code_00291bc0, gen_code_00291bc0);
  aux_ptr = gen_tbl_0048b830;
  work_ptr = (void *) frame.slot_158;
  do
  {
    item_ptr = (void *) work_ptr;
    object_ptr = (void *) aux_ptr;
    temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
    call_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
    data_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
    GT_STORE_P(item_ptr->ptr_0 , GT_LOAD_P(void, object_ptr->voidptr_0));
    GT_STORE_P(item_ptr->ptr_4 , temp_ptr);
    GT_STORE_P(item_ptr->ptr_8 , call_ptr);
    GT_STORE_P(item_ptr->ptr_c , (void *) data_ptr);
    temp_ptr = (s32 *) GT_LOAD_P(void, gen_ptr_0048b960);
    aux_ptr = ((void *) object_ptr) + 0x10;
    work_ptr = (void *) (&item_ptr->voidptr_10);
  }
  while ((((void *) object_ptr) + 0x10) != gen_arru8ptr_0048b960);
  GT_STORE_P(item_ptr->ptr_14 , GT_LOAD_P(void, object_ptr->voidptr_14));
  GT_STORE_P(item_ptr->ptr_10 , temp_ptr);
  work_ptr = (void *) (((u8 *) frame.slot_158) + 4);
  if (GT_LOAD_P(LocalView_p2_b10_00_00292ec0_ptr8, frame.slot_158[0])->u32_0 != gen_data_004f2fdc)
  {
    item_ptr = (void *) frame.slot_158;
    do
    {
      item_ptr = (void *) (&item_ptr->ptr_c);
      FUN_00429750(object, GT_LOAD_P(LocalView_p2_b10_00_00292ec0_ptr8, frame.slot_158[0]), work_ptr);
      GT_STORE_P(frame.slot_158[0] , GT_LOAD_P(void, item_ptr->voidptr_0));
      work_ptr = (GT_PTR32(s32) *) (((u8 *) work_ptr) + 12);
    }
    while (GT_LOAD_P(LocalView_p2_b10_00_00292ec0_ptr8, frame.slot_158[0])->u32_0 != gen_data_004f2fdc);
  }
  return;
}
