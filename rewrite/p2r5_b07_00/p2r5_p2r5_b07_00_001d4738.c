/* GT PSP EBOOT 0x001d4738 - leaf helper */
#include "p2r5_b07_00.h"
u32 p2r5_p2r5_b07_00_001d4738(Arg0Object_02fd9d *object, u32 value2, u32 value3)
{
  s32 count;
  s32 index;
  LocalView_p2r5_b07_00_001d4738_tmp2 *entry;
  float sum;
  /* plain add.s sums; slot 0x1c8 returns a count (blez skips the loop), slot 0x1d4 takes the index */
  object->f32_9c = GenAddF(object->f32_84, object->f32_88);
  count = GT_LOAD_FN(Vcall_001d4738_1, GT_LOAD_P(Vtable_001d4738_object, object->ptr_0)->ptr_1c8)(object, value2, value3);
  if (count > 0)
  {
    index = 0;
    do
    {
      sum = object->f32_9c;
      entry = GT_LOAD_FN(Vcall_001d4738_2, GT_LOAD_P(Vtable_001d4738_object, object->ptr_0)->ptr_1d4)(object, index);
      index = index + 1;
      sum = GenAddF(sum, GenAddF(GenAddF(entry->f32_c, entry->f32_10), entry->f32_14));
      object->f32_9c = sum;
    }
    while (count != index);
  }
  return GT_LOAD_FN(Vcall_001d4738_3, GT_LOAD_P(Vtable_001d4738_object, object->ptr_0)->ptr_19c)(object);
}
