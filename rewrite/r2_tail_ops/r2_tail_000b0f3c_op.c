/* GT PSP EBOOT 0x000b0f3c - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_tail_000b0f3c_op(GenObj_tailfin_arg0_5c6261 *arg, GenObj_tailfin_arg1_ece6aa *arg_b)
{
  u16 slot;
  GenObj_tailfin_000b0f3c_tmp *item;
  u32 slot_b;
  GenObj_tailfin_000b0f3c_tmp3 *item_b;
  s32 val;
  if ((arg->f_4 == 0) || (arg->f_8 == 0))
  {
    label_1:
    slot_b = 0;

  }
  else
  {
    if (GT_LOAD_P(GenObj_tailfin_GenObjNest_000b0f3c_1, arg->f_c) == 0)
    {
      return 0;
    }
    if (arg->f_10 == 0)
    {
      return 0;
    }
    if (arg->f_18 == 0)
    {
      return 0;
    }
    if (arg->f_1c == 0)
    {
      return 0;
    }
    if (arg->f_20 == 0)
    {
      return 0;
    }
    item_b = GT_LOAD_P(GenObj_tailfin_000b0f3c_tmp3, arg->f_28);
    if (item_b == 0)
    {
      return 0;
    }
    if (arg->f_2c == 0)
    {
      return 0;
    }
    if (arg->f_30 == 0)
    {
      return 0;
    }
    switch (arg_b->f_4)
    {
      case 0:
        goto label_1;

      case 1:
        slot_b = 1;
        item_b->f_94_u8 = (u8) arg_b->f_8;
        break;

      case 2:
        val = (s8) arg_b->f_8;
        if (val == 0)
      {
        slot = item_b->f_2 & 0xfffb;
        item_b->f_2 = slot;
      }
      else
      {
        slot = item_b->f_2 | 4;
        item_b->f_2 = slot;
      }
        if (GT_LOAD_P(GenObj_tailfin_GenObjNest_000b0f3c_1, arg->f_c)->f_3 == '\x02')
      {
        if (val == 0)
        {
          slot_b = 0;
          item_b->f_2 = slot & 0xfffe;
        }
        else
        {
          item = r2_fn_c_000db13c(arg->f_10_u32, arg->f_14);
          slot_b = 0;
          if (item->f_18 == 0)
          {
            item_b->f_2 = item_b->f_2 | 1;
          }
        }
      }
      else
      {
        slot_b = 0;
      }
        break;

      case 3:
        slot_b = 1;
        if (GT_LOAD_P(GenObj_tailfin_GenObjNest_000b0f3c_1, arg->f_c)->f_3 == '\x02')
      {
        val = 0;
        if (arg_b->f_c == 0)
        {
          if (((u32) arg_b->f_8) < 0x36ee81u)
          {
            val = arg_b->f_8 * 3;
          }
          else
          {
            val = 0;
          }
        }
        slot_b = 1;
        item_b->f_8 = -val;
      }
        break;

      case 4:
        slot_b = 1;
        item_b->f_97_u8 = ((u8) arg_b->f_8) | item_b->f_97_u8;
        break;

      case 5:
        slot = item_b->f_2;
        val = arg_b->f_8;
        item_b->f_2 = slot | 0x10;
        if (val < 0)
      {
        slot_b = 1;
        item_b->f_2 = (slot & 0xffdf) | 0x10;
      }
      else
      {
        slot_b = 1;
        item_b->f_2 = slot | 0x30;
        item_b->f_a6 = (s8) val;
      }
        break;

      case 6:
        val = arg_b->f_8;
        if (val < 0)
      {
        slot_b = 1;
        item_b->f_a7_u8 = 0xff;
      }
      else
      {
        if (0x50 < val)
        {
          val = 0x50;
        }
        slot_b = 1;
        item_b->f_a7 = (s8) val;
      }
        break;

      case 7:
        slot = item_b->f_2;
        val = (s8) arg_b->f_8;
        item_b->f_2 = slot | 0x40;
        if (val == 0)
      {
        slot_b = 1;
        item_b->f_2 = (slot & 0xff7f) | 0x40;
      }
      else
      {
        slot_b = 1;
        item_b->f_2 = slot | 0xc0;
      }
        break;

      default:
        slot_b = 0;

    }

  }
  return slot_b;
}
