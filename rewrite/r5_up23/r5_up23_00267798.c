/* GT PSP EBOOT 0x00267798 - leaf helper */
#include "r5_up23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

s32 r5_up23_00267798(GenObj_up23_arg0_df4146 *source, u8 *input, s32 target)
{
  s32 byte_position;
  u8 *scan_ptr;
  u8 *data_ptr;
  u32 slot;
  GenObj_up23_00267798_ptr2 *node;
  slot = source->f_20;
  node = (void *) (&source->f_1c);
  if (slot < (*((u32 *) (((void *) GT_LOAD_P(GenObj_up23_00267798_ptr2, source->f_1c)) + (-0xc)))))
  {
    byte_position = 0;
    if (target == 0)
    {
      byte_position = 0;
    }
    else
    {
      do
      {
        source->f_20 = slot + 1;
        scan_ptr = (void *) GT_LOAD_P(void, node->f_0_ptr);
        if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
        {
          callee_960a21_00384ff8(node);
          scan_ptr = (void *) GT_LOAD_P(void, node->f_0_ptr);
        }
        data_ptr = input + byte_position;
        byte_position = byte_position + 1;
        *data_ptr = *((u8 *) (scan_ptr + slot));
        if (target == byte_position)
        {
          return byte_position;
        }
        slot = source->f_20;
      }
      while (slot < (*((u32 *) (((void *) GT_LOAD_P(void, node->f_0_ptr)) + (-0xc)))));
    }
  }
  else
  {
    source->f_14 = 1;
    byte_position = 0;
  }
  return byte_position;
}
