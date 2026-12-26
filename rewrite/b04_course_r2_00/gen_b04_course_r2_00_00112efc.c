/* GT PSP EBOOT 0x00112efc - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00112efc(Arg0Object_ebc10e *value, u32 value2, u32 value3, Arg3Object_819939 *object4)
{
  s32 state;
  LocalView_b04_course_r2_00_00112efc_ptr *object_ptr;
  void *aux_ptr;
  u32 result;
  s32 status;
  LocalView_b04_course_r2_00_00112efc_tmp5 *item_ptr;
  s32 offset;
  s32 delta;
  FUN_00112a3c(value);
  if (object4 != 0)
  {
    value->u8_18 = 0;
    state = GT_LOAD_FN(Vcall_00112efc_1, GT_LOAD_P(Vtable_00112efc_object4, object4->ptr_0)->ptr_8)(object4);
    if (0 < state)
    {
      delta = 0;
      (void) status;
      while (1)
      {
        object_ptr = (void *) GT_LOAD_FN(Vcall_00112efc_2, GT_LOAD_P(Vtable_00112efc_object4, object4->ptr_0)->ptr_c)(object4, delta, 0);
        status = GT_LOAD_FN(Vcall_00112efc_1, GT_LOAD_P(Vtable_00112efc_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        if (0 < status)
        {
          (void) item_ptr;
          offset = 0;
          while (1)
          {
            aux_ptr = (void *) GT_LOAD_FN(Vcall_00112efc_3, GT_LOAD_P(Vtable_00112efc_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, offset);
            result = GT_LOAD_FN(Vcall_00112efc_4, GT_LOAD_P(Vtable_00112efc_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr, offset);
            item_ptr = FUN_00112c58(value, aux_ptr);
            if (item_ptr != 0)
            {
              FUN_00112d48(item_ptr, value2, value3, aux_ptr, result, value->u8_19);
              value->u8_18 = (value->u8_18 != '\0') || (item_ptr->s8_15 != '\0');
            }
            if (status == (offset + 1))
              break;
            (void) item_ptr;
            offset = offset + 1;
          }

        }
        delta = delta + 1;
        if (state == delta)
          break;
        (void) status;
      }

    }
  }
  return;
}
