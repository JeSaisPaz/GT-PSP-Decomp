/* GT PSP EBOOT 0x003a5710 - leaf helper */
#include "p2r9g_b14_00.h"
u32 *p2r9g_p2r9g_b14_00_003a5710(Arg0Object_e295ef *value, u32 *object2, Arg2Object_ce7be5 *object3)
{
  Frame_003a5710 frame;
  s32 offset;
  s32 delta;
  LocalView_p2r9g_b14_00_003a5710_ptr *object_ptr;
  LocalView_p2r9g_b14_00_003a5710_ptr2 *item_ptr;
  LocalView_p2r9g_b14_00_003a5710_tmp3 *node_ptr;
  LocalView_p2r9g_b14_00_003a5710_ptr3 *record_ptr;
  s32 state;
  offset = value->s32_4;
  state = (offset - ((s32) ((__INTPTR_TYPE__) object3))) >> 3;
  item_ptr = (void *) object2;
  GT_STORE_P(frame.slot_40 , (void *) object3);
  if (0 < state)
  {
    offset = 0;
    do
    {
      item_ptr->u32_0 = object3->u32_0;
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a5710_tmp3, object3->ptr_4);
      record_ptr = (void *) (&item_ptr->ptr_4);
      if (((void *) node_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_00_003a5710_ptr3, item_ptr->ptr_4))
      {
        if (node_ptr == 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a5710_tmp3, record_ptr->ptr_0);
        }
        else
        {
          node_ptr->s32_4 = node_ptr->s32_4 + 1;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a5710_tmp3, record_ptr->ptr_0);
        }
        if (object_ptr == 0)
        {
          label_1:
          GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);

        }
        else
        {
          delta = object_ptr->s32_4;
          object_ptr->s32_4 = delta + (-1);
          if (delta == 1)
          {
            GT_LOAD_FN(Vcall_003a5710_1, GT_LOAD_P(Vtable_003a5710_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
            delta = object_ptr->s32_8;
            object_ptr->s32_8 = delta + (-1);
            if (delta == 1)
            {
              GT_LOAD_FN(Vcall_003a5710_1, GT_LOAD_P(Vtable_003a5710_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
              goto label_1;
            }
            GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
          }
        }
      }
      offset = offset + 1;
      object3 = ((void *) object3) + 8;
      item_ptr = ((void *) item_ptr) + 8;
    }
    while (state != offset);
    offset = value->s32_4;
  }
  FUN_003a4fb0(item_ptr, offset, frame.slot_50);
  value->u32_4 = value->s32_4 - ((((u8 *) GT_LOAD_P(Arg2Object_ce7be5, frame.slot_40)) - ((u8 *) object2)) & 0xfffffff8U);
  return object2;
}
