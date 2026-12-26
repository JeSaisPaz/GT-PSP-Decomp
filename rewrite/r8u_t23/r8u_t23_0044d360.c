/* GT PSP EBOOT 0x0044d360 - tree/map node insert helper */
#include "r8u_t23.h"

static u32 key_is_greater(GenObj_t23_arg2_5af54a *key, GenObj_t23_arg3_394a56 *node)
{
  u32 i;
  u8 *kb = (u8 *) GT_LOAD_P(void, key->f_14);
  u8 *nb = (u8 *) GT_LOAD_P(void, node->f_4);
  if (key->f_10 == 0 && node->f_0 != 0)
    return 0;
  if (key->f_10 != 0 && node->f_0 == 0)
    return 1;
  if (key->f_18 != node->f_8)
    return key->f_18 > node->f_8;
  for (i = 0; i < key->f_18; i++)
  {
    if (nb[i] < kb[i])
      return 1;
    if (kb[i] < nb[i])
      return 0;
  }
  return 0;
}

GenObj_t23_0044d360_tmp *r8u_t23_0044d360(GenObj_t23_arg0_5c4f79 *value, s32 value2, GenObj_t23_arg2_5af54a *value3, GenObj_t23_arg3_394a56 *object4)
{
  u32 result2;
  GenObj_t23_0044d360_tmp *entry;
  u8 *src;
  u8 *dst;
  u32 len;
  u32 i;

  if (value2 == 0)
  {
    if ((void *) value3 == (void *) ((u8 *) value + 4))
      result2 = 1;
    else
      result2 = key_is_greater(value3, object4);
  }
  else
  {
    result2 = 1;
  }

entry = (GenObj_t23_0044d360_tmp *) gen_callee_00331da0(0x20);
  if (r8u_ptr_word(entry) != 0xfffffff0u)
  {
    len = object4->f_8;
    entry->f_10 = object4->f_0;
    entry->f_14 = 0;
    entry->f_18 = len;
    if (0 < (s32) len)
    {
      entry->f_14 = gen_callee_0036061c(gt_ptr_from_u32((u32) len));
      if (0 < (s32) entry->f_18)
      {
        i = 0;
        src = (u8 *) GT_LOAD_P(void, object4->f_4);
        while (1)
        {
          dst = (u8 *) GT_LOAD_P(void, entry->f_14_ptr) + i;
          i++;
          *dst = src[(s32) (i - 1)];
          if (entry->f_18 <= i)
            break;
          src = (u8 *) GT_LOAD_P(void, object4->f_4);
        }
      }
    }
    entry->f_1c = object4->f_c;
  }
  gen_callee_0035b2b8(result2, entry, (void *) value3, (void *) ((u8 *) value + 4));
  value->f_14 = value->f_14 + 1;
  return entry;
}
