/* GT PSP EBOOT 0x003895d8 - leaf helper */
#include "r7u_std.h"

u8 *r7u_std_003895d8(u8 *value, u8 *value2, u8 *value3, u8 *value4, R7uCode object5)
{
  u8 *tmp;
  u8 *tmp2;
  u8 *tmp3;
  u8 *tmp4;
  u8 *tmp5;
  if ((value != value2) && ((tmp5 = value3 + 1, value3 != value4)))
  {
    if (value4 == tmp5)
    {
      do
      {
        tmp5 = ((R7uFn_vp_vp_vp) object5)(value, value3);
        if (tmp5 != 0)
        {
          return value;
        }
        value = value + 1;
      }
      while (value2 != value);
      return value;
    }
    if (value != value2)
    {
      while (1)
      {
        while (tmp3 = value, tmp = ((R7uFn_vp_vp_vp) object5)(tmp3, value3), tmp == 0)
        {
          value = tmp3 + 1;
          if (value == value2)
          {
            return value;
          }
        }

        while (tmp = ((R7uFn_vp_vp_vp) object5)(tmp3, value3), tmp == 0)
        {
          tmp3 = tmp3 + 1;
          if (tmp3 == value2)
          {
            return tmp3;
          }
        }

        if (value2 == tmp3)
        {
          return tmp3;
        }
        value = tmp3 + 1;
        if (value2 == value)
          break;
        tmp = value;
        tmp4 = tmp5;
        while (tmp2 = ((R7uFn_vp_vp_vp) object5)(tmp, tmp4), tmp2 != 0)
        {
          tmp4 = tmp4 + 1;
          if (tmp == (((value4 - tmp5) + value) + (-1)))
          {
            return tmp3;
          }
          tmp = tmp + 1;
          if (tmp == value2)
          {
            return value2;
          }
        }

      }

      value = value2;
    }
  }
  return value;
}
