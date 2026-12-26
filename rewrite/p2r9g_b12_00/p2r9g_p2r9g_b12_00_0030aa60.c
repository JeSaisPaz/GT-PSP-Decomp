/* GT PSP EBOOT 0x0030aa60 - leaf helper */
#include "p2r9g_b12_00.h"
u64 p2r9g_p2r9g_b12_00_0030aa60(u32 value)
{
  Frame_0030aa60 frame;
  s32 *aux_ptr;
  LocalView_p2r9g_b12_00_0030aa60_tmp *object_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_p2r9g_b12_00_0030aa60_ptr2 *item_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b12_00_0030aa60_ptr4 *node_ptr;
  void *call_ptr;
  FUN_00308e58(frame.slot_150);
  FUN_0030a0cc(frame.slot_110);
  object_ptr = gt_ptr_from_u32(FUN_0030aa48(frame.slot_110, value));
  if (object_ptr != 0)
  {
    object_ptr->u32_7c = 0xd;
    FUN_00309e3c(object_ptr);
    temp_ptr = ((void *) object_ptr) + 0xa8;
    aux_ptr = (void *) frame.slot_150;
    do
    {
      node_ptr = (void *) aux_ptr;
      item_ptr = (void *) temp_ptr;
      word = item_ptr->u32_4;
      data_word = item_ptr->u32_8;
      field_value = item_ptr->u32_c;
      node_ptr->u32_0 = item_ptr->u32_0;
      temp_ptr = ((void *) item_ptr) + 0x10;
      node_ptr->u32_4 = word;
      node_ptr->u32_8 = data_word;
      node_ptr->u32_c = field_value;
      aux_ptr = (void *) (&node_ptr->u32_10);
    }
    while (temp_ptr != (((void *) object_ptr) + 0xd8));
    word = *temp_ptr;
    data_word = item_ptr->u32_14;
    node_ptr->u32_18 = item_ptr->u32_18;
    node_ptr->u32_10 = word;
    node_ptr->u32_14 = data_word;
    thunk_FUN_0030c29c(object_ptr);
  }
  object_ptr = 0;
  call_ptr = 0;
  if (GT_LOAD_P(LocalView_p2r9g_b12_00_0030aa60_tmp, frame.slot_150[0]) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0030aa60_tmp, frame.slot_150[4]);
    call_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0030aa60_tmp, frame.slot_150[5]);
  }
  FUN_00309df0(frame.slot_110);
  return (((u64) ((__UINTPTR_TYPE__) call_ptr)) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr));
}
