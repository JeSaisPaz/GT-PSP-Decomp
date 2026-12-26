/* GT PSP EBOOT 0x00319348 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_00319348(GenObj_2c_n_arg0_1c58d9 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  u32 result;
  u32 offset;
  GenObj_2c_n_00319348_ptr *entry;
  u32 word;
  (void) value2;
  word = 0;
  gen_callee_003304e0(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 4);
  result = gen_callee_00319080(value, 0, value3, value4);
  offset = ~result;
  if (((s32) result) < 0)
  {
    word = 1;
    entry = (void *) ((u8 *) GT_LOAD_P(GenObj_2c_n_00319348_ptr, value->f_2c) + ((s32) (offset * 0x10)));
    if (offset != value->f_34_u32)
    {
      gen_callee_00375bac(((void *) entry) + 0x10, entry, (value->f_34_u32 - offset) * 0x10);
    }
    entry->f_8 = value5;
    entry->f_c = value6;
    entry->f_0 = value3;
    entry->f_4 = value4;
    value->f_34 = value->f_34 + 1;
  }
  gen_callee_0033057c(((void *) value) + 4);
  return word;
}
