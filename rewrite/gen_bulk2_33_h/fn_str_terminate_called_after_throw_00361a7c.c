/* GT PSP EBOOT 0x00361a7c - leaf helper */
#include "gen_bulk2_33_h.h"

void fn_str_terminate_called_after_throw_00361a7c(void)
{
  GenFrame_00361a7c frame;
  GenObj_33_h_00361a7c_tmp *entry;
  u32 result;
  u32 result2;
  if (gen_u8_0056eba8 == '\0')
  {
    gen_u8_0056eba8 = '\x01';
    entry = gen_callee_00361c84();
    if (entry == 0)
    {
      entry = gen_callee_003756c4();
      gen_callee_00375618(gen_str_004b1e00, 1, 0x2d, entry->f_c);
      gen_callee_00373b04();
    }
    result2 = entry->f_4;
    frame.f_20[0] = -1;
    result = gen_callee_00000514(result2, 0, 0, frame.f_20);
    entry = gen_callee_003756c4();
    gen_callee_00375618(gen_str_004b1dbc, 1, 0x30, entry->f_c);
    if (frame.f_20[0] != 0)
      goto label_1;
    entry = gen_callee_003756c4();
    gen_callee_00374808(result, entry->f_c);
    entry = gen_callee_003756c4();
    gen_callee_00375618(gen_arru8_004b1df0, 1, 2, entry->f_c);
    while (frame.f_20[0] != 0)
    {
      gen_callee_0035e50c();
      label_1:
      entry = gen_callee_003756c4();

      gen_callee_00374808(result2, entry->f_c);
      entry = gen_callee_003756c4();
      gen_callee_00375618(gen_arru8_004b1df0, 1, 2, entry->f_c);
    }

    gen_callee_00331254(result);
    gen_callee_0035e50c();
  }
  entry = gen_callee_003756c4();
  gen_callee_00375618(gen_str_004b1d9c, 1, 0x1d, entry->f_c);
  gen_callee_00373b04();
}
