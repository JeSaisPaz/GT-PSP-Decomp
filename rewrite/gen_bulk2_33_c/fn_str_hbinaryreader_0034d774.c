/* GT PSP EBOOT 0x0034d774 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 fn_str_hbinaryreader_0034d774(GenObj_33_c_arg0_c5c70b *value)
{
  GenFrame_0034d774 frame;
  GenObj_33_c_0034d774_tmp *entry;
  u32 result;
  s8 state;
  s8 *handle;
  handle = frame.f_2f;
  do
  {
    entry = gen_callee_0034df38(value->f_c20);
    if (entry == 0)
      goto label_1;
    state = '\0';
    if (entry->f_c != '\0')
    {
      state = entry->f_4;
    }
    *handle = state;
    handle = ((void *) handle) + 1;
    if (state == '>')
    {
      return 1;
    }
    if (state == '<')
    {
      fn_str_hbinaryreader_0034d774(value);
    }
  }
  while (handle != frame.f_2f + sizeof(frame.f_2f));
  entry = gen_callee_003786bc(frame.f_2f, gen_str_004b1768, 6);
  result = value->f_c20;
  if (entry == 0)
  {
    result = gen_callee_0034df7c(result, gen_arru8_004b1770);
  }
  else
  {
    while (entry = gen_callee_0034e1a8(result, &frame.f_30), entry != 0)
    {
      if (frame.f_30 == '<')
      {
        fn_str_hbinaryreader_0034d774(value);
      }
      if (frame.f_30 == '>')
      {
        return 1;
      }
      result = value->f_c20;
    }

    label_1:
    result = 0;

  }
  return result;
}
