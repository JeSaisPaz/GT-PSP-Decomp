/* GT PSP EBOOT 0x002a767c - leaf helper */
#include "r5_up57.h"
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

GT_PTR32(void) *r5_up57_002a767c(GT_PTR32(void) *source_object, u8 source)
{
  u32 len;
  u8 *byte_ptr;
  u32 new_len;
  byte_ptr = (u8 *) (GT_LOAD_P(void, *source_object));
  len = *((u32 *) (byte_ptr + (-0xc)));
  new_len = len + 1;
  if (((*((u32 *) (byte_ptr + (-8)))) < new_len) || (0 < (*((s32 *) (byte_ptr + (-4))))))
  {
    callee_003824ec(source_object, new_len);
    byte_ptr = (u8 *) (GT_LOAD_P(void, *source_object));
    len = *((u32 *) (byte_ptr + (-0xc)));
  }
  byte_ptr[len] = source;
  byte_ptr = (u8 *) (GT_LOAD_P(void, *source_object));
  *((u32 *) (byte_ptr + (-4))) = 0;
  *((u32 *) (byte_ptr + (-0xc))) = new_len;
  byte_ptr[new_len] = gen_u8_004b3430;
  return source_object;
}
