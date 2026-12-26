/* GT PSP EBOOT 0x0007bfbc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007bfbc(GenObj_front_06_arg0_bbb0c7 *object, void *object2, u32 value3)
{
  s32 offset;
  GenObj_front_06_0007bfbc_ptr *entry;
  s32 state;
  entry = (void *) (&object->f_74);
  gen_callee_eb5189_00066d04(object, object2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004bd1c8);
  GT_STORE_P(object->f_70 , gen_tbl_004bd204);
  offset = gen_callee_be4eff_0035e344(0x78);
  gen_callee_6f1c8c_00082a60(offset + 4);
  gen_callee_c3ec71_0006ba58(offset + 0x14);
  gen_callee_c0279b_00080ac8(offset + 0x28);
  gen_callee_4e27af_0006d0dc(offset + 0x3c);
  gen_callee_bee4ea_0006bc04(offset + 0x50);
  gen_callee_d026a1_0006bdb0(offset + 100);
  gen_callee_fd8a09_0006b8bc(offset + 0x50, 1);
  object->f_74 = offset;
  if ((gen_u8_00571e08 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571e08), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e10 , gen_tbl_004bd270);
    gen_callee_a3228d_00360494(gen_arru8_00571e08);
  }
  GT_STORE_P(object->f_78 , gen_arru8_00571e10);
  gen_callee_3239f2_00066aa4(object, ((void *) GT_LOAD_P(void, entry->f_0)) + 4);
  gen_callee_3239f2_00066aa4(object, ((void *) GT_LOAD_P(void, entry->f_0)) + 0x14);
  gen_callee_3239f2_00066aa4(object, ((void *) GT_LOAD_P(void, entry->f_0)) + 0x28);
  gen_callee_3239f2_00066aa4(object, ((void *) GT_LOAD_P(void, entry->f_0)) + 0x3c);
  return;
}
