/* GT PSP EBOOT 0x002b4430 - leaf helper */
#include "r5_up91.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

s8 *r5_up91_002b4430(GenObj_up91_arg0_dd5427 *value, s8 value2)
{
  s8 state;
  GenObj_up91_002b4430_ptr *entry;
  s32 offset;
  s8 *handle;
  s8 *handle2;
  value->f_c_u8 = 0;
  gen_callee_e80398_002b436c(value);
  handle = (void *) GT_LOAD_P(GenObj_up91_002b4430_ptr, value->f_4);
  if (handle == 0)
  {
    handle = 0;
  }
  else
  {
    state = *handle;
    if (state == '\0')
    {
      handle = 0;
    }
    else
    {
      if ((state == '\"') || (state == '\''))
      {
        handle2 = (s8 *) (((u8 *) handle) + 1);
        if (value2 == '\0')
        {
          handle = handle2;
        }
        do
        {
          entry = gen_callee_4b71d7_00377a50(handle2, state);
          handle2 = (s8 *) (((u8 *) handle) + 1);
          GT_STORE_P(value->f_4_ptr1 , entry);
          if (value2 == '\0')
          {
            if (entry != 0)
            {
              entry->f_0 = '\0';
              GT_STORE_P(value->f_4_ptr3 , (void *) (&entry->f_1));
            }
            goto label_1;
          }
          if (entry == 0)
          {
            offset = value->f_8;
            goto label_2;
          }
          if (entry->f_0 == '\0')
          {
            offset = value->f_8;
            goto label_2;
          }
          GT_STORE_P(value->f_4_ptr3 , (void *) (&entry->f_1));
          state = entry->f_1;
          if (state == '\0')
          {
            offset = value->f_8;
            goto label_2;
          }
        }
        while ((state == '\'') || (state == '\"'));
      }
      gen_callee_5420b7_002b43cc(value);
      handle2 = (void *) GT_LOAD_P(GenObj_up91_002b4430_ptr, value->f_4);
      value->f_c = *handle2;
      if ((*handle2) == '\0')
      {
        offset = value->f_8;
      }
      else
      {
        *handle2 = '\0';
        GT_STORE_P(value->f_4_ptr3 , (void *) ((s8 *) (((u8 *) handle2) + 1)));
        label_1:
        offset = value->f_8;

      }
      label_2:
      value->f_8 = offset + 1;

    }
  }
  return handle;
}
