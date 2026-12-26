/* GT PSP EBOOT 0x003003d8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_003003d8(GenObj_2c_retry_arg0_d1fb48 *object)
{
  object = GT_LOAD_P(GenObj_2c_retry_arg0_d1fb48, object->f_0);
  object->f_9a = 0xffff;
  object->f_9c = 0;
  object->f_98 = 0xffff;
  object->f_1c = 0xffff;
  object->f_1e = 0xffff;
  object->f_20 = 0;
  gen_callee_878eee_00445930(&object->f_2c, object->f_2c, object->f_30);
  gen_callee_89a841_00445dc0(&object->f_38, object->f_38, object->f_3c);
  object->f_e = 0xffff;
  object->f_10 = 0;
  object->f_c = 0xffff;
  gen_callee_ddf7bc_00445a28(object, GT_LOAD_P(GenObj_2c_retry_arg0_d1fb48, object->f_0), GT_LOAD_P(u32, object->f_4));
  object->f_52 = 0xffff;
  object->f_54 = 0;
  object->f_50 = 0xffff;
  gen_callee_8a9c36_00445b00(&object->f_44, GT_LOAD_P(u16, object->f_44), GT_LOAD_P(u16, object->f_48));
  object->f_6e = 0xffff;
  object->f_70 = 0;
  object->f_6c = 0xffff;
  gen_callee_8c040e_00445c28(&object->f_60, GT_LOAD_P(u32, object->f_60), GT_LOAD_P(u32, object->f_64));
  object->f_8a = 0xffff;
  object->f_8c = 0;
  object->f_88 = 0xffff;
  gen_callee_6330d1_00445d08(&object->f_7c, GT_LOAD_P(u16, object->f_7c), GT_LOAD_P(u16, object->f_80));
  return;
}
