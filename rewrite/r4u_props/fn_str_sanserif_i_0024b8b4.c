/* GT PSP EBOOT 0x0024b8b4 - leaf helper */
#include "r4u_props.h"

u32 fn_str_sanserif_i_0024b8b4(u32 value, u32 value2, s32 value3)
{
  R4uFrame_0024b8b4 frame;
  u32 result;
  u32 row;
  GT_PTR32(u8) *row_names;
  u8 *row_name;
  if (value3 == 0)
  {
    r4u_callee_00332018(frame.f_cc, 0, 0xa8);
    frame.f_cc[0] = 0x41200000;
    frame.f_b2 = 2;
    frame.f_b8 = 0;
    frame.f_b6 = 0;
    if (GT_LOAD_P(void, r4u_ptr_004db65c) != 0)
    {
      row_names = r4u_tbl_004db670;
      row = 0;
      row_name = GT_LOAD_P(u8, r4u_ptr_004db65c);
      do
      {
        if (r4u_callee_00418dcc(value, row_name) == 0)
        {
          R4uFontRow_0024b8b4 *entry = &r4u_fontrow_004db64c[row];
          frame.f_cc[0] = entry->f_4;
          frame.f_b2 = (u16) entry->f_0;
          frame.f_b8 = (u16) entry->f_8;
          frame.f_b6 = (u16) entry->f_c;
          break;
        }
        row_name = GT_LOAD_P(u8, *row_names);
        row += 1;
        row_names += 5;
      }
      while (row_name != 0);
    }
    result = sceFontFindOptimumFont(value2, frame.f_cc, &frame.f_d0);
    if ((frame.f_d0 != 0) || ((result = sceFontOpen(value2, result, 0, &frame.f_d0), frame.f_d0 != 0)))
    {
      result = 0;
    }
  }
  else
  {
    result = sceFontOpenUserFile(value2, value3, 0, &frame.f_d0);
    if (frame.f_d0 != 0)
    {
      result = 0;
    }
  }
  return result;
}
