/* GT PSP EBOOT 0x002af258 - leaf helper */
#include "r5_up64.h"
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

GT_PTR32(void) *r5_up64_002af258(GT_PTR32(void) *source_object, u32 source)
{
  u8 flags;
  s32 byte_position;
  s32 ch;
  u8 *scan_ptr;
  u8 *byte_ptr;
  u32 slot;
  GT_STORE_P(*source_object, (void *) gen_arru8_00570fdc);
  while (ch = callee_233571_002aeb50(source), ch != (-1))
  {
    byte_ptr = (u8 *) (GT_LOAD_P(void, *source_object));
    slot = (*((s32 *) (byte_ptr + (-0xc)))) + 1;
    if (((*((u32 *) (byte_ptr + (-8)))) < slot) || (0 < (*((s32 *) (byte_ptr + (-4))))))
    {
      callee_003824ec(source_object, slot);
      byte_ptr = (u8 *) (GT_LOAD_P(void, *source_object));
      byte_position = *((s32 *) (byte_ptr + (-0xc)));
    }
    else
    {
      byte_position = *((s32 *) (byte_ptr + (-0xc)));
    }
    flags = gen_u8_004b3430;
    *((s8 *) (byte_ptr + byte_position)) = (s8) ch;
    scan_ptr = (u8 *) (GT_LOAD_P(void, *source_object));
    *((u32 *) (scan_ptr + (-4))) = 0;
    *((u32 *) (scan_ptr + (-0xc))) = slot;
    *((u8 *) (scan_ptr + slot)) = flags;
  }

  return source_object;
}
