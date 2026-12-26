/* GT PSP EBOOT 0x000ef60c - in-place quicksort of 16-byte keyed records */
#include "r2_tail_ops.h"

void r2_tail_000ef60c_op(void *context, R2TailSortRec_000ef60c *records, s32 low, s32 high)
{
  s32 left, right, mid;
  R2TailSortRec_000ef60c tmp;
  float pivot;

  (void) context;
  if (high < 0)
    return;
  do
  {
    mid = ((s32) (((u32) low) + ((u32) high))) >> 1;
    pivot = records[mid].key;
    left = low;
    right = high;
    while (1)
    {
      while (records[left].key < pivot)
        left++;
      while (pivot < records[right].key)
        right--;
      if (left >= right)
        break;
      tmp = records[left];
      records[left] = records[right];
      records[right] = tmp;
      left++;
      right--;
    }
    if (low < left - 1)
      r2_tail_000ef60c_op(context, records, low, left - 1);
    low = right + 1;
  } while (low < high);
}
