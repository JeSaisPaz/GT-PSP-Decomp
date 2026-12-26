/* GT PSP EBOOT 0x00087748 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00087748(GenObj_front_08_arg0_3732d6 *value, u32 value2)
{
  GenFrame_00087748 frame;
  GenObj_front_08_00087748_tmp *entry;
  GenObj_front_08_00087748_tmp2 *entry2;
  GenObj_front_08_00087748_ptr *entry3;
  entry = gen_callee_5a1c81_000d6588(value->f_4, value2);
  entry2 = gen_callee_0cd8fb_000d6788(value->f_4, value2);
  entry2 = GT_LOAD_P(GenObj_front_08_00087748_tmp2, entry2->f_54);
  if ((((entry->f_8 != '\0') && ((entry = gen_callee_409c85_000d8858(value->f_4, value2), entry == 0))) && ((entry = gen_callee_a36651_000d72c8(value->f_4, value2), entry != 0))) && (entry2 == ((void *) 5)))
  {
    frame.f_b0[0] = 0x23;
    frame.f_a8 = value2;
    gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
  }
  entry3 = gen_callee_2c2ba1_000d6588(value->f_4, value2);
  return GT_LOAD_FN(GenVfn_00087748_1, GT_LOAD_P(GenVt_00087748_ptr, entry3->f_0)->f_1c)(entry3, 0);
}
