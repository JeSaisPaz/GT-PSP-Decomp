/* GT PSP EBOOT 0x002c572c - select the play name with a flat index in a name list. */
#include "r5u_b10.h"

u32 r5u_b10_002c572c(void *context, char *out, s32 size, R5uB10PlayNameList_002c572c *list, s32 index)
{
  R5uB10PlayNameInner_002c572c *inner;
  GT_PTR32(R5uB10PlayNameEntry_002c572c) *entry_ptr;
  GT_PTR32(R5uB10PlayNameEntry_002c572c) *end;
  R5uB10PlayNameEntry_002c572c *entry;
  s32 resource;
  s32 count;
  s32 prev;
  s32 next;
  s32 num;

  (void)context;
  inner = GT_LOAD_P(R5uB10PlayNameInner_002c572c, list->f_4);
  entry_ptr = GT_LOAD_P(GT_PTR32(R5uB10PlayNameEntry_002c572c), inner->f_30);
  end = GT_LOAD_P(GT_PTR32(R5uB10PlayNameEntry_002c572c), inner->f_34);
  if (entry_ptr != end)
  {
    entry = GT_LOAD_P(R5uB10PlayNameEntry_002c572c, *entry_ptr);
    count = 0;
    for (;;)
    {
      entry_ptr = entry_ptr + 1;
      prev = count;
      next = prev;
      if (entry != 0)
      {
        resource = entry->f_10;
        num = r5u_callee_002d8988(resource, 0);
        next = prev + num;
        if (index < prev)
        {
          end = GT_LOAD_P(GT_PTR32(R5uB10PlayNameEntry_002c572c), inner->f_34);
        }
        else
        {
          if (index < next)
          {
            GT_PTR32(const char) names[num];
            r5u_callee_002d8988(resource, names);
            r5u_callee_00378830(out, GT_LOAD_P(const char, names[index - prev]), (u32)size);
            out[size - 1] = 0;
            return 1;
          }
          end = GT_LOAD_P(GT_PTR32(R5uB10PlayNameEntry_002c572c), inner->f_34);
        }
      }
      if (entry_ptr == end)
      {
        break;
      }
      entry = GT_LOAD_P(R5uB10PlayNameEntry_002c572c, *entry_ptr);
      count = next;
    }
  }
  out[0] = 0;
  return 0;
}
