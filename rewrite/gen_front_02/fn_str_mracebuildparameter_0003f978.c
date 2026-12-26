/* GT PSP EBOOT 0x0003f978 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracebuildparameter_0003f978(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0003f978 frame;
  u32 *handle;
  u32 *handle2;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front02_0003f978_ptr3 *entry;
  GenObj_front02_0003f978_ptr4 *entry2;
  u32 *handle3;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_0003f5a8(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004987cc);
    }
    handle = gen_callee_0003f404(frame.f_2c[0]);
    gen_callee2_002579ec(frame.f_2c);
    gen_callee2_0003f5a8(&frame.f_30, value4);
    if (frame.f_30 == 0)
    {
      gen_callee_00257b7c(gen_str_004987cc);
    }
    handle2 = gen_callee2_0003f404(frame.f_30);
    gen_callee2_002579ec(&frame.f_30);
    handle3 = handle2;
    do
    {
      entry2 = (void *) handle3;
      entry = (void *) handle;
      word = entry2->f_4;
      word2 = entry2->f_8;
      word3 = entry2->f_c;
      entry->f_0 = entry2->f_0;
      handle3 = ((void *) entry2) + 0x10;
      entry->f_4 = word;
      entry->f_8 = word2;
      entry->f_c = word3;
      handle = &entry->f_10;
    }
    while (handle3 != (((void *) handle2) + 128));
    word = *handle3;
    entry->f_14 = entry2->f_14;
    entry->f_10 = word;
  }
  return;
}
