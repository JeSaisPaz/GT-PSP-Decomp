/* GT PSP EBOOT 0x002275dc - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_002275dc(u8 *object)
{
  GenFrame_002275dc frame;
  void *handle;
  GenObj_save_22_002275dc_tmp2 *entry;
  u32 result;
  handle = gen_callee_bdb3e6_0030579c();
  entry = gen_callee_93b1bb_00305a04(handle);
  if (entry->f_4 != '\0')
  {
    gen_callee_22a518_0032c27c(entry);
  }
  result = gen_callee_1e8c12_0032e7ac(gen_arru8_00565170, 0);
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
