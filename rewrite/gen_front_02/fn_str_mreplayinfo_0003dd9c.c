/* GT PSP EBOOT 0x0003dd9c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mreplayinfo_0003dd9c(u8 *object, void *object2)
{
  GenFrame_0003dd9c frame;
  void *handle;
  GenObj_front02_0003dd9c_tmp2 *entry;
  u32 word;
  gen_callee_0003d8b4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00498584);
  }
  handle = gen_callee2_0003d77c(frame.f_1c[0]);
  gen_callee2_002579ec(frame.f_1c);
  entry = gen_callee2_0008ab9c(handle);
  word = entry->f_14;
  gen_callee_00281b1c(&frame.f_20, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee4_00257ad8(object, frame.f_20);
  }
  return gen_callee_002579ec(&frame.f_20);
}
