/* GT PSP EBOOT 0x0032bad0 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0032bad0(Arg0Object_86dbf4 *value, Arg1Object_20387f *object2, s32 value3)
{
  s32 word;
  s32 data_word;
  LocalView_p2_b12_00_0032bad0_tmp3 *object_ptr;
  s32 offset;
  s32 delta;
  s32 state;
  if ((3 < value3) && ((delta = object2->s32_0, (delta - 1U) < 0x10)))
  {
    object2 = (void *) (&object2->s32_4);
    state = value->s32_12a8;
    FUN_003304e0(((void *) value) + 0x8fc);
    FUN_00332018(((void *) value) + 0x928, 0, 0x980);
    if (0 < delta)
    {
      offset = 0;
      object_ptr = (void *) value;
      do
      {
        word = object2->s32_4;
        data_word = object2->s32_8;
        object_ptr->s32_928 = object2->s32_0;
        offset = offset + 1;
        object_ptr->s32_92c = word;
        object_ptr->s32_930 = data_word;
        object_ptr = ((void *) object_ptr) + 0x98;
        if ((object2->s32_0 == value->s32_a0) && (object2->s32_4 == value->s32_a4))
        {
          value->s32_12a8 = object2->s32_8;
        }
        object2 = ((void *) object2) + 0x10;
      }
      while (delta != offset);
    }
    FUN_0033057c(((void *) value) + 0x8fc);
    if ((state == (-1)) && ((-1) < value->s32_12a8))
    {
      FUN_0032b690(value);
      return;
    }
  }
  return;
}
