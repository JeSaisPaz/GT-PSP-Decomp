/* GT PSP EBOOT 0x002b0090 - leaf helper */
#include "r5_up87.h"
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

GenObj_up87_arg0_8c0040 *fn_str_basic_string_substr_002b0090(GenObj_up87_arg0_8c0040 *object, GenObj_up87_arg1_dff840 *value2, s32 value3)
{
  GenFrame_002b0090 frame;
  s32 state;
  GenObj_up87_002b0090_ptr *entry;
  u32 offset;
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  if (value3 < value2->f_18)
  {
    entry = (void *) (((u8 *) GT_LOAD_P(GenObj_up87_002b0090_ptr, value2->f_1c)) + (value3 * 8));
    offset = entry->f_0;
    if ((*((u32 *) ((void *) (((u8 *) GT_LOAD_P(void, value2->f_24)) + (-0xc))))) < offset)
    {
      gen_callee_61df07_00356edc(gen_str_004afd90);
    }
    gen_callee_79bb45_0038996c(frame.f_1c, &value2->f_24, offset, entry->f_4 - offset);
    gen_callee_4782e4_003815e0(object, frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
    }
  }
  return object;
}
