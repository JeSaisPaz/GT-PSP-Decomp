/* GT PSP EBOOT 0x0038eaa4 - partition a range by primary key ascending and secondary key descending */
#include "gen_bulk2_38_a.h"
#include "../include/gt_fpu.h"

GenObj_38_a_arg2_0e669a *gen_38_a_0038eaa4(GenObj_38_a_arg2_0e669a *left, GenObj_38_a_arg2_0e669a *right, GenObj_38_a_arg2_0e669a *pivot)
{
  float pivot_primary;
  float pivot_secondary;
  float current_primary;
  float swapped_secondary;
  float current_secondary;

  pivot_primary = pivot->f_0;
  pivot_secondary = pivot->f_4;
  do
  {
    while (1)
    {
      for (; current_primary = left->f_0, current_primary < pivot_primary; left = left + 1)
      {
      }

      if (current_primary <= pivot_primary)
      {
        break;
      }
      right = right - 1;
    scan_secondary:
      while (1)
      {
        for (; pivot_primary < right->f_0; right = right - 1)
        {
        }

        if ((right->f_0 < pivot_primary) || (((s32) gt_fpu_bits(right->f_4)) <= ((s32) gt_fpu_bits(pivot_secondary))))
        {
          break;
        }
        right = right - 1;
      }

      if (right <= left)
      {
        return left;
      }
      swapped_secondary = right->f_4;
      current_secondary = left->f_4;
      left->f_0 = right->f_0;
      left->f_4 = swapped_secondary;
      left = left + 1;
      right->f_4 = current_secondary;
      right->f_0 = current_primary;
    }

    if (((s32) gt_fpu_bits(pivot_secondary)) <= ((s32) gt_fpu_bits(left->f_4)))
    {
      right = right - 1;
      goto scan_secondary;
    }
    left = ((GenObj_38_a_arg2_0e669a *) ((void *) left + 0x8));
  }
  while (1);
}
