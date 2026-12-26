/* GT PSP EBOOT 0x0033cd54 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033cd54(Arg0Object_13c3f5 *value, u32 value2, u32 value3, Arg3Object_20da47 *value4, s32 value5)
{
  LocalView_p2_b12_01_0033cd54_tmp *object_ptr;
  (void) value2;
  (void) value3;
  if ((value5 == 0xc) && ((object_ptr = thunk_FUN_0033ae18(((void *) value) + 0x8dc, value4->u16_a), object_ptr != 0)))
  {
    object_ptr->u8_4 = 1;
    FUN_0033c2ac(value);
    if (GT_LOAD_FN(Vcall_0033cd54_1, value->ptr_14) != 0)
    {
      GT_LOAD_FN(Vcall_0033cd54_1, value->ptr_14)(value4->u16_a, value->u32_18);
      return;
    }
  }
  return;
}
