/* GT PSP EBOOT 0x0032b5d0 - clear any matching entries among fifteen 0x98-byte slots */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032b5d0(GenObj_2c_r_arg0_3ad99f *value, GenObj_2c_r_arg1_112b77 *object2)
{
  GenObj_2c_r_arg0_3ad99f *slot = value;
  u8 *lock_context = (u8 *)value + 0x8fc;
  s32 index = 1;
  s32 key;
  u32 tag_value;

  key = object2->f_0;
  tag_value = (u32)(*(u8 *) (void *) &object2->f_4);
  gen_callee_003304e0(lock_context);
  do
  {
    index = index + 1;
    if ((slot->f_9c0 == key) && (slot->f_9c4 == tag_value))
    {
      gen_callee_00332018(&slot->f_9c0, 0, 0x98);
    }
    slot = (void *)((u8 *)slot + 0x98);
  }
  while (index != 0x10);
  gen_callee_0033057c(lock_context);
  return;
}
