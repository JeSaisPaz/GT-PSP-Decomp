/* GT PSP EBOOT 0x0024f45c - leaf helper */
#include "p2r9g_b09_00.h"
LocalView_p2r9g_b09_00_0024f45c_tmp *fn_str_stmember_0024f45c(Arg0Object_d8cecb *value)
{
  Frame_0024f45c frame;
  LocalView_p2r9g_b09_00_0024f45c_ptr *object_ptr;
  LocalView_p2r9g_b09_00_0024f45c_tmp *item_ptr;
  u32 result;
  s32 offset;
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_54);
  if (((s32) ((__INTPTR_TYPE__) aux_ptr)) < 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f45c_tmp, value->ptr_44);
    value->u32_54 = 1;
    if ((((void *) value) + 0x3c) != item_ptr)
    {
      offset = item_ptr->s32_14;
      while (1)
      {
        if (offset == 0)
        {
          FUN_00257b7c(gen_str_004ab594);
        }
        thunk_FUN_00257a78(frame.slot_30, offset + 0xc);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f45c_ptr, frame.slot_30[0]);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f45c_ptr, frame.slot_30[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ab548);
        }
        offset = GT_LOAD_FN(Vcall_0024f45c_1, GT_LOAD_P(Vtable_0024f45c_ptr, object_ptr->ptr_0)->ptr_124)(object_ptr);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024f45c_ptr, frame.slot_30[0]);
        if (value->s32_54 < offset)
        {
          if (GT_LOAD_P(LocalView_p2r9g_b09_00_0024f45c_ptr, frame.slot_30[0]) == 0)
          {
            FUN_00257b7c(gen_str_004ab548);
          }
          result = GT_LOAD_FN(Vcall_0024f45c_1, GT_LOAD_P(Vtable_0024f45c_ptr, object_ptr->ptr_0)->ptr_124)(object_ptr);
          value->u32_54 = result;
        }
        item_ptr = (void *) thunk_FUN_0035b100(item_ptr);
        FUN_002579ec(frame.slot_30);
        if (((void *) item_ptr) == (((void *) value) + 0x3c))
          break;
        offset = item_ptr->s32_14;
      }

    }
  }
  item_ptr = (void *) GT_LOAD_P(void, value->voidptr_54);
  return item_ptr;
}
