/* GT PSP EBOOT 0x0043aa44 - partition a pair range around a pivot value and return the split. */
#include "r8u_t33.h"

struct R8uT33Pair *r8u_t33_0043aa44(struct R8uT33Pair *first, struct R8uT33Pair *end, const struct R8uT33Pair *item)
{
  float pivot = item->value;

  for (;;)
  {
    float left_value;
    struct R8uT33Pair *right;

    for (;;)
    {
      left_value = first->value;
      if (!(left_value < pivot))
        break;
      first++;
    }

    right = end - 1;
    if (pivot < (end - 1)->value)
    {
      const float *scan = &(end - 2)->value;
      float previous;
      do
      {
        previous = *scan;
        right--;
        scan -= 2;
      }
      while (pivot < previous);
    }

    end = right;
    if (end <= first)
      break;

    {
      u32 left_key = first->key;
      float right_value = end->value;
      u32 right_key = end->key;
      first->key = right_key;
      first->value = right_value;
      first++;
      end->key = left_key;
      end->value = left_value;
    }
  }
  return first;
}
