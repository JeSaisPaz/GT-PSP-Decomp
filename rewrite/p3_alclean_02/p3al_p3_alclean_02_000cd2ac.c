/* GT PSP EBOOT 0x000cd2ac - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000cd2ac(Arg0Object_06692d *object, s32 value2, u32 value3, u32 value4)
{
  LocalView_p3_alclean_02_000cd2ac_tmp *object_ptr;
  LocalView_p3_alclean_02_000cd2ac_tmp2 *item_ptr;
  void *aux_ptr;
  float value_f;
  if ((((object->u32_18 == 0) && ((object_ptr = FUN_9ec7_000d6588(value2, value3), object_ptr != 0))) && (0 < (s32) gt_fpu_bits(object_ptr->f32_10))) && ((value_f = (float) FUN_000f7100(0.0f, object->f32_0, value4, 0), value_f <= GenMulF(GenDivF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(object_ptr->f32_10)), 3.6f), 3.0f))))
  {
    item_ptr = (void *) FUN_7699_000d2358(value2 + 4);
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      object_ptr->f32_10 = GenBitsF32((u32) 0);
    }
    else
    {
      object_ptr = FUN_7699_000d2358(value2 + 4);
      if (((object_ptr == ((void *) 6)) && ((object_ptr = FUN_edc6_000d72c8(value2, value3), object_ptr != 0))) && ((object_ptr = FUN_000d5f80(value2), object_ptr != 0)))
      {
        item_ptr = 0;
        do
        {
          aux_ptr = ((void *) item_ptr) + 1;
          item_ptr = FUN_78d2_000d6588(value2, item_ptr);
          if (item_ptr != 0)
          {
            item_ptr->u32_10 = 0;
          }
          item_ptr = aux_ptr;
        }
        while (object_ptr != aux_ptr);
      }
    }
  }
  return;
}
