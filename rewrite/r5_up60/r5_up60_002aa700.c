/* GT PSP EBOOT 0x002aa700 - leaf helper */
#include "r5_up60.h"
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

u32 *r5_up60_002aa700(u32 *object, GenObj_up60_arg1_5c4f79 *value2)
{
  GenFrame_002aa700 frame;
  GenObj_up60_002aa700_ptr *entry;
  gen_callee_a12f4e_00257ab8(object, gen_arrs32_004f2ed8);
  if (value2->f_14 != 7)
  {
    GT_STORE_P(frame.f_2c , value2);
    gen_callee_10fa6f_002aa20c(frame.f_28, &frame.f_2c);
    entry = gen_callee_583cf8_00257c20(0x14, 4);
    gen_callee_3757f5_00257828(entry);
    GT_STORE_P(entry->f_0 , gen_tbl_004d1e30);
    gen_callee_47dfbc_002aa214(((void *) entry) + 0xc, frame.f_28);
    entry->f_10 = 0;
    GT_STORE_P(frame.f_30 , entry);
    gen_callee_42c723_00257ab8(&frame.f_24, &frame.f_30);
    if (object != (&frame.f_24))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_24);
    }
    gen_callee_3403e7_002579ec(&frame.f_24);
    gen_callee_3403e7_002579ec(frame.f_28);
  }
  return object;
}
