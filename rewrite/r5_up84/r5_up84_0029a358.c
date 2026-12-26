/* GT PSP EBOOT 0x0029a358 - leaf helper */
#include "r5_up84.h"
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

GenObj_up84_arg0_dcd9be *r5_up84_0029a358(GenObj_up84_arg0_dcd9be *source, u8 input)
{
  u32 len;
  u8 *byte_ptr;
  u32 new_len;
  GT_PTR32(void) *frame_ptr;
  frame_ptr = (GT_PTR32(void) *) GT_LOAD_P(void, source->f_20);
  byte_ptr = (u8 *) (GT_LOAD_P(void, *frame_ptr));
  len = *((u32 *) (byte_ptr + (-0xc)));
  new_len = len + 1;
  if (((*((u32 *) (byte_ptr + (-8)))) < new_len) || (0 < (*((s32 *) (byte_ptr + (-4))))))
  {
    callee_003824ec(frame_ptr, new_len);
    byte_ptr = (u8 *) (GT_LOAD_P(void, *frame_ptr));
    len = *((u32 *) (byte_ptr + (-0xc)));
  }
  byte_ptr[len] = input;
  byte_ptr = (u8 *) (GT_LOAD_P(void, *frame_ptr));
  *((u32 *) (byte_ptr + (-4))) = 0;
  *((u32 *) (byte_ptr + (-0xc))) = new_len;
  byte_ptr[new_len] = gen_u8_004b3430;
  return source;
}
