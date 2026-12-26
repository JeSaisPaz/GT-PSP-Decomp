/* GT PSP EBOOT 0x0028e3f4 - leaf helper */
#include "p2r9g_b10_00.h"
Arg0Object_377032 *p2r9g_p2r9g_b10_00_0028e3f4(Arg0Object_377032 *object, Arg1Object_c80f8c *value2)
{
  Frame_0028e3f4 frame;
  LocalView_p2r9g_b10_00_0028e3f4_tmp *object_ptr;
  FUN_00272aa0(object);
  if (value2 != 0)
  {
    object_ptr = (void *) value2;
    if (value2->s32_c == 0)
    {
      label_1:
      FUN_73c9_00272aa0(frame.slot_20);

      FUN_00277fd0(object_ptr, frame.slot_20, gen_arru8_004f2f14);
      if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028e3f4_obj1, frame.slot_20[0]) != 0)
      {
        GT_LOAD_FN(Vcall_0028e3f4_1, GT_LOAD_P(Vtable_0028e3f4_obj1, GT_LOAD_P(LocalView_p2r9g_b10_00_0028e3f4_obj1, frame.slot_20[0])->ptr_0)->ptr_cc)(GT_LOAD_P(LocalView_p2r9g_b10_00_0028e3f4_obj1, frame.slot_20[0]), object, 0, 0);
        if (GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028e3f4_1, object->ptr_0) == 0)
        {
          FUN_00257b7c(gen_str_004adf74);
          GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028e3f4_1, object->ptr_0)->ptr_c , (void *) value2);
        }
        else
        {
          GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028e3f4_1, object->ptr_0)->ptr_c , (void *) value2);
        }
      }
      FUN_002579ec(frame.slot_20);
    }
    else
    {
      for (object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028e3f4_tmp, value2->ptr_38); (object_ptr != 0) && (object_ptr->s32_4 != 0); object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028e3f4_tmp, object_ptr->ptr_38))
      {
        if (object_ptr->s32_c == 0)
          goto label_1;
      }

    }
  }
  return object;
}
