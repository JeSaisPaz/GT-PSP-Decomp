/* GT PSP EBOOT 0x000588a8 - leaf helper */
#include "gen_sg2_c1.h"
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

u32 gen_sg2_c1_000588a8(GenObj_sg2_c1_arg0_20b470 *object)
{
  GenFrame_000588a8 frame;
  s32 offset;
  GenObj_sg2_c1_000588a8_ptr *entry;
  s32 offset2;
  s32 offset3;
  gen_callee_a875ed_003304e0(((void *) object) + 8);
  entry = GT_LOAD_P(GenObj_sg2_c1_000588a8_ptr, object->f_0);
  offset3 = 0;
  if (0 < entry->f_4)
  {
    offset2 = 0;
    offset = entry->f_0;
    while (1)
    {
      offset = *((s32 *)(__INTPTR_TYPE__) ((offset + offset2) + 0x1c));
      offset3 = offset3 + 1;
      offset2 = offset2 + 0x188;
      if (offset != (-1))
      {
        gen_callee_282950_000a39ac(frame.f_30, 0);
        gen_callee_1effc0_0005dc2c(GT_LOAD_P(s32, object->f_4), offset, frame.f_30);
        gen_callee_7ab1f8_000a3548(frame.f_30);
        entry = GT_LOAD_P(GenObj_sg2_c1_000588a8_ptr, object->f_0);
      }
      if (entry->f_4 <= offset3)
        break;
      offset = entry->f_0;
    }

  }
  gen_callee_bdf83c_0033057c(((void *) object) + 8);
  return gen_callee_7140f7_000583c8(object);
}
