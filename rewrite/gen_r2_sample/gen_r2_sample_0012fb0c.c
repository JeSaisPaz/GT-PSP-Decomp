/* GT PSP EBOOT 0x0012fb0c - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_0012fb0c(GenObj_r2_sample_arg0_d690de *value)
{
  u8 row[0x20];   /* sp+0: specdb_read_row_by_code's out buffer (t0 = sp) */
  u8 result;
  u64 code;
  s32 state;
  /* the u64 code (value+0x78 lo, +0x7c hi) rides in a2:a3 for both specdb calls */
  code = ((u64) value->f_7c << 32) | value->f_78;
  state = gen_callee_001328dc(gen_callee_001323fc(), code);
  if (state != 0)
  {
    gen_callee2_00132584(gen_callee_001323fc(), code, row);
    result = gen_callee_0012e4ec(value, row[0xd], row[0xf], row[0xe]);
    value->f_129 = result;
    result = gen_callee_0012e4ec(value, row[0x10], row[0x12], row[0x11]);
    value->f_12a = result;
  }
  return (u8) (state != 0);
}
