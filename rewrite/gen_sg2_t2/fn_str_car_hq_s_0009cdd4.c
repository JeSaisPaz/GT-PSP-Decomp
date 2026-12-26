/* GT PSP EBOOT 0x0009cdd4 - leaf helper */
#include "gen_sg2_t2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void fn_str_car_hq_s_0009cdd4(u32 value, s32 value2, u32 value3, u32 value4, u32 value5)
{
  u32 result;
  s8 *handle;
  handle = 0;
  switch (value)
  {
    case 0:
      handle = (void *) gen_str_0049c8dc;
      break;

    case 1:
      handle = (void *) gen_str_0049c8e8;
      break;

    case 2:
      handle = (void *) gen_str_0049c8f8;
      break;

    case 3:
      handle = (void *) gen_str_0049c908;
      break;

    case 4:
      handle = (void *) gen_str_0049c91c;
      break;

    case 5:
      handle = (void *) gen_str_0049c92c;
      break;

    case 6:
      handle = (void *) gen_str_0049c938;
      break;

    case 7:
      handle = (void *) gen_str_0049c948;
      break;

    case 8:
      handle = (void *) gen_str_0049c958;
      goto label_1;

    case 9:
      handle = (void *) gen_str_0049c96c;
      label_1:
    result = 0x72;

      if (value2 == 0)
    {
      result = 0x66;
    }
      gen_callee_5aed65_0033367c(gt_ptr_from_u32(value4), value5, handle, value3, result);
      return;

    case 10:
      handle = (void *) gen_str_0049c8cc;

  }

  gen_callee_9da9bd_0033367c(gt_ptr_from_u32(value4), value5, handle, value3);
  return;
}
