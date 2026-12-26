/* GT PSP EBOOT 0x002b95ec - leaf helper */
#include "r5_up95.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

s32 r5_up95_002b95ec(u32 *source_object, s32 source)
{
  GenFrame_002b95ec frame;
  void *data_ptr;
  s32 count;
  s32 fill_idx;
  void *byte_ptr;
  u8 *frame_ptr;
  GenObj_up95_002b95ec_ptr2 *node;
  frame_ptr = frame.f_a0;
  data_ptr = callee_004160c4(gen_arru8_004fbac4);
  callee_00378830(frame.f_a0, data_ptr, 0x80);
  count = 0;
  if (0 < source)
  {
    node = (void *) source_object;
    count = 0;
    do
    {
      byte_ptr = callee_00379ca4(frame_ptr, gen_arrs8_004b03b8);
      if (byte_ptr == 0)
      {
        source_object = (u32 *) (((u8 *) source_object) + (count * 4));
        fill_idx = count;
        do
        {
          fill_idx = fill_idx + 1;
          *source_object = 0xffffffff;
          source_object = (u32 *) (((u8 *) source_object) + 4);
        }
        while (((s32) (__INTPTR_TYPE__) fill_idx) < ((s32) (__INTPTR_TYPE__) source));
        return count;
      }
      count = count + 1;
      data_ptr = callee_003457a0(byte_ptr);
      GT_STORE_P(node->f_0_ptr1 , data_ptr);
      frame_ptr = 0;
      node = ((void *) node) + 4;
    }
    while (source != count);
  }
  return count;
}
