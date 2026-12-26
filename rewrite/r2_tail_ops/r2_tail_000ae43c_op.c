/* GT PSP EBOOT 0x000ae43c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000ae43c_op(GenObj_t16_arg0_7ac249 *arg)
{
  s8 *arr;
  s8 *ref;
  u32 index_b;
  u32 index_c;
  u8 *dst;
  u32 index_e;
  u32 status;
  GT_PTR32(void) *ref_b;
  u8 *base;
  ref_b = &arg->f_310_ptr;
  r2_fn_p_000afde8(ref_b, arg);
  index_b = (u32) arg->f_320;
  if (index_b != 0)
  {
    index_e = 0;
    arr = (s8 *)GT_LOAD_P(void, *ref_b);
    base = (u8 *) GT_LOAD_P(void, arg->f_2dc_ptr);
    while (1)
    {
      ref = arr + index_e;
      index_e = index_e + 1;
      if ((-1) < (*ref))
      {
        r2_fn_p_000b0740(base);
        index_b = (u32) arg->f_320;
      }
      if (index_b <= index_e)
        break;
      arr = (s8 *)GT_LOAD_P(void, *ref_b);
      base = base + 0x400;
    }
  }
  base = (u8 *) GT_LOAD_P(void, arg->f_2dc_ptr);
  if (index_b != 0)
  {
    index_e = 0;
    if (index_b != 1)
    {
      while (1)
      {
        arr = (s8 *)GT_LOAD_P(void, *ref_b);
        status = index_e + 1;
        if (((-1) < arr[index_e]) && (status < index_b))
        {
          dst = base + (status * 0x400);
          index_c = status;
          while (1)
          {
            ref = arr + index_c;
            index_c = index_c + 1;
            if (arr[index_e] == (*ref))
            {
              r2_fn_p_000b076c(base + (index_e * 0x400), dst);
            }
            dst = dst + 0x400;
            if (index_c == index_b)
              break;
            arr = (s8 *)GT_LOAD_P(void, *ref_b);
          }
        }
        if ((index_b - 1) <= status)
          break;
        index_e = status;
      }
      index_b = (u32) arg->f_320;
      base = (u8 *) GT_LOAD_P(void, arg->f_2dc_ptr);
    }
  }
  if (index_b != 0)
  {
    index_e = 0;
    arr = (s8 *)GT_LOAD_P(void, *ref_b);
    while (1)
    {
      ref = arr + index_e;
      index_e = index_e + 1;
      if ((-1) < (*ref))
      {
        r2_fn_p_000b05bc(base);
        index_b = (u32) arg->f_320;
      }
      if (index_b <= index_e)
        break;
      arr = (s8 *)GT_LOAD_P(void, *ref_b);
      base = base + 0x400;
    }
  }
  return;
}
