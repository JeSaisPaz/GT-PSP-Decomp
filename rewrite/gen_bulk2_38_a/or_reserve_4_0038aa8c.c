/* GT PSP EBOOT 0x0038aa8c - reserve storage for a vector without changing its size */
#include "gen_bulk2_38_a.h"

void or_reserve_4_0038aa8c(GenObj_38_a_arg0_20387f *vector, u32 capacity)
{
  u8 stack_buffer[16];
  GenObj_38_a_arg0_20387f *storage = vector;
  s32 begin;
  s32 current_end;
  s32 new_begin;
  s32 new_bytes;

  if (0x3fffffff < capacity)
  {
    storage = (void *)gen_str_0049b59c;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_0049b59c));
  }
  begin = storage->f_0;
  if (((u32)((storage->f_8 - begin) >> 2)) < capacity)
  {
    current_end = storage->f_4;
    new_bytes = 0;
    if (capacity != 0)
    {
      new_bytes = (s32)(capacity << 2);
      new_begin = (s32)gen_callee_00331da0((u32)new_bytes);
    }
    else
    {
      new_begin = 0;
    }
    gen_callee_0038a87c(begin, current_end, new_begin, &stack_buffer[0]);
    gen_callee_0038a4d0(vector->f_0, vector->f_4, &stack_buffer[1]);
    if (vector->f_0 != 0)
    {
      gen_callee_00331254(*((u32 *) (((void *) vector) + 0x0)));
    }
    vector->f_8 = new_begin + new_bytes;
    vector->f_4 = new_begin + (((current_end - begin) >> 2) * 4);
    vector->f_0 = new_begin;
  }
  return;
}
