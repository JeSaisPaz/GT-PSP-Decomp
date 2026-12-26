/* GT PSP EBOOT 0x0008fbac - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008fbac(GenObj_front_08_arg0_e1d901 *object, s32 value2)
{
  u32 result;
  GenObj_front_08_0008fbac_ptr *entry;
  GenObj_front_08_0008fbac_tmp2 *entry2;
  entry = (void *) GT_LOAD_P(GenObj_front_08_0008fbac_tmp2, object->f_0);
  if (entry->f_8 != 0)
  {
    gen_callee_8940b3_00331254(entry->f_8);
    GT_LOAD_P(GenObj_front_08_0008fbac_tmp2, object->f_0)->f_8 = 0;
    entry = (void *) GT_LOAD_P(GenObj_front_08_0008fbac_tmp2, object->f_0);
  }
  entry->f_0 = value2;
  if (value2 != 0)
  {
    entry2 = GT_LOAD_P(GenObj_front_08_0008fbac_tmp2, object->f_0);
    result = gen_callee_c42b20_003274d8(0x10, value2 << 5);
    entry2->f_8 = result;
    gen_callee_65709b_fixc878be_00332018(GT_LOAD_P(GenObj_front_08_0008fbac_tmp2, object->f_0)->f_8, 0, value2 << 5);
  }
  GT_LOAD_P(GenObj_front_08_0008fbac_tmp2, object->f_0)->f_4 = 0;
  return;
}
