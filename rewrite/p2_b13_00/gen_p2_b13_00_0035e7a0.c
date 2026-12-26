/* GT PSP EBOOT 0x0035e7a0 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035e7a0(Arg0Object_9266ff *value, Arg1Object_130a34 *object2, u32 value3, u32 value4, float fvalue5)
{
  u32 word;
  u32 data_word;
  u32 result;
  (void) value3;
  word = 1;
  if (value->s32_4 == object2->s32_4)
    return word;  /* original 0x35e7c0/0x35e7cc return value in v0 at 0x35e7d4 */
  if (3 < value4)
    return 0;
  result = GT_LOAD_FN(Vcall_0035e7a0_1, GT_LOAD_P(Vtable_0035e7a0_object2, object2->ptr_0)->ptr_14)(object2, value, gt_ptr_from_u32(value3), 0, 0, object2, fvalue5);
  return result;
}
