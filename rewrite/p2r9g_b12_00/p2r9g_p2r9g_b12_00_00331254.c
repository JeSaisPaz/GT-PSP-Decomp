/* GT PSP EBOOT 0x00331254 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00331254(s32 value)
{
  Frame_00331254 frame;
  void *aux_ptr;
  s16 state;
  s32 status;
  LocalView_p2r9g_b12_00_00331254_tmp3 *object_ptr;
  LocalView_p2r9g_b12_00_00331254_tmp4 *item_ptr;
  LocalView_p2r9g_b12_00_00331254_tmp5 *node_ptr;
  LocalView_p2r9g_b12_00_00331254_tmp6 *record_ptr;
  LocalView_p2r9g_b12_00_00331254_tmp7 *owner_ptr;
  u32 *temp_ptr;
  void *cursor;
  u8 *gen_arru16_0048fb4c_bytes = (u8 *) gen_arru16_0048fb4c;
  if (value != 0)
  {
    FUN_003304e0(gen_arru8_00565278);
    frame.slot_30[0] = 0;
    status = FUN_00330fd4(frame.slot_30, gen_arru8_005652a0, value);
    if ((-1) < status)
    {
      object_ptr = (LocalView_p2r9g_b12_00_00331254_tmp3 *) ((__INTPTR_TYPE__) ((status * 0xc) + frame.slot_30[0]));
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00331254_tmp7, object_ptr->ptr_10);
      temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
      record_ptr = (LocalView_p2r9g_b12_00_00331254_tmp6 *) ((__INTPTR_TYPE__) ((u32) owner_ptr->u16_14));
      if (((s32) (((u32) ((__UINTPTR_TYPE__) record_ptr)))) < 0x2b)
      {
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + (((u32) (*((u16 *) (gen_arru16_0048fb4c_bytes + (((s32) ((__INTPTR_TYPE__) record_ptr)) * 2))))) * ((value - ((s32) ((__INTPTR_TYPE__) temp_ptr))) / ((s32) ((u32) (*((u16 *) (gen_arru16_0048fb4c_bytes + (((s32) ((__INTPTR_TYPE__) record_ptr)) * 2)))))))));
      }
      *temp_ptr = owner_ptr->u32_10;
      GT_STORE_P(owner_ptr->ptr_10 , (void *) ((void *) temp_ptr));
      state = owner_ptr->s16_1a + 1;
      owner_ptr->s16_1a = state;
      if (state == 1)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00331254_tmp5, owner_ptr->ptr_4);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00331254_tmp6, owner_ptr->ptr_8);
        if (item_ptr == 0)
        {
          cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) record_ptr)) * 4));
          GT_STORE_P(*((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_00565358)) + cursor)), (void *) object_ptr);
        }
        else
        {
          GT_STORE_P(item_ptr->ptr_8 , (void *) object_ptr);
          cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 2));
        }
        if (object_ptr != 0)
        {
          GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
        }
        record_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) gen_arru32_005652a8)) + cursor)));
        if ((record_ptr == 0) || (((void *) record_ptr) < ((void *) owner_ptr)))
        {
          node_ptr = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) gen_arru32_005652a8)) + cursor)), (void *) owner_ptr);
        }
        else
        {
          aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
          node_ptr = (void *) record_ptr;
          while (record_ptr = aux_ptr, record_ptr != 0)
          {
            if (((void *) record_ptr) < ((void *) owner_ptr))
            {
              GT_STORE_P(node_ptr->ptr_8 , (void *) owner_ptr);
              goto label_1;
            }
            node_ptr = (void *) record_ptr;
            aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
          }

          GT_STORE_P(node_ptr->ptr_8 , (void *) owner_ptr);
        }
        label_1:
        GT_STORE_P(owner_ptr->ptr_4 , (void *) node_ptr);

        GT_STORE_P(owner_ptr->ptr_8 , (void *) record_ptr);
        if (record_ptr == 0)
        {
          state = owner_ptr->s16_1a;
        }
        else
        {
          state = owner_ptr->s16_1a;
          GT_STORE_P(record_ptr->ptr_4 , (void *) owner_ptr);
        }
      }
      if ((u16) state == (u16) owner_ptr->s16_18)
      {
        FUN_00330e44(gen_arrs32_005652a0, owner_ptr->u16_14, owner_ptr);
        FUN_003310c8(gen_arru8_005652a0, frame.slot_30[0], status);
      }
    }
    FUN_0033057c(gen_arru8_00565278);
  }
  return;
}
