/* GT PSP EBOOT 0x000582c8 - leaf helper */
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

void gen_sg2_c1_000582c8(GenObj_sg2_c1_arg0_ac7652 *object)
{
  GenObj_sg2_c1_000582c8_tmp *entry;
  GenObj_sg2_c1_000582c8_ptr *entry2;
  s32 offset;
  s32 offset2;
  entry2 = GT_LOAD_P(GenObj_sg2_c1_000582c8_ptr, object->f_0);
  if (0 < entry2->f_4)
  {
    offset2 = 0;
    offset = 0;
    entry = GT_LOAD_P(GenObj_sg2_c1_000582c8_tmp, entry2->f_0);
    while (1)
    {
      offset2 = offset2 + 1;
      entry = ((void *) entry) + offset;
      offset = offset + 0x188;
      if ((entry->f_16 != '\0') && ((entry = GT_LOAD_P(GenObj_sg2_c1_000582c8_tmp, entry->f_1c), ((s32) (__INTPTR_TYPE__) entry != -1))))
      {
        gen_callee_e689c0_0005ac98(GT_LOAD_P(s32, object->f_4), entry);
        entry2 = GT_LOAD_P(GenObj_sg2_c1_000582c8_ptr, object->f_0);
      }
      if (entry2->f_4 <= offset2)
        break;
      entry = GT_LOAD_P(GenObj_sg2_c1_000582c8_tmp, entry2->f_0);
    }

  }
  return;
}
