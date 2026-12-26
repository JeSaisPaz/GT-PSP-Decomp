/* GT PSP EBOOT 0x003bbe68 - leaf helper */
#include "p2_b14_01.h"
u32 gen_p2_b14_01_003bbe68(u32 value, Arg1Object_d3dcac *object2)
{
  Frame_003bbe68 frame;
  s32 state;
  LocalView_p2_b14_01_003bbe68_ptr *object_ptr;
  u8 *cursor;
  s32 *aux_ptr;
  LocalView_p2_b14_01_003bbe68_ptr3 *item_ptr;
  u32 word;
  u64 result;
  (void) value;
  word = object2->u32_0;
  FUN_00358094(object2);
  object_ptr = 0;
  item_ptr = GT_LOAD_P(LocalView_p2_b14_01_003bbe68_ptr3, object2->ptr_18);
  while (1)
  {
    if (item_ptr == 0)
      break;
    aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
    GT_STORE_P(frame.slot_4c , item_ptr);
    GT_STORE_P(frame.slot_48 , object_ptr);
    result = FUN_003b91b8(&object2->ptr_18, &frame.slot_4c);
    frame.slot_44 = result;
    frame.slot_30 = result;
    GT_LOAD_FN(Vcall_003bbe68_1, GT_LOAD_P(Vtable_003bbe68_ptr3, item_ptr->ptr_0)->ptr_4)(item_ptr);
    object_ptr = (void *) item_ptr;
    item_ptr = (void *) aux_ptr;
  }

  object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003bbe68_ptr, object2->ptr_10);
  if (object_ptr != 0)
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor != ((void *) 1))
    {
      cursor = GT_LOAD_P(void, object2->voidptr_8);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_003bbe68_2, GT_LOAD_P(Vtable_003bbe68_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  cursor = GT_LOAD_P(void, object2->voidptr_8);
  label_1:
  if (((cursor + (-0xc)) != gen_arru8_00571298) && ((state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), state < 1)))
  {
    thunk_FUN_00331254(cursor + (-0xc), frame.slot_50);
  }

  FUN_1eba_00331254(object2);
  return word;
}
