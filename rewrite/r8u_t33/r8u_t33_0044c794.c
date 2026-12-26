/* GT PSP EBOOT 0x0044c794 - deep-copy a range of string records. */
#include "r8u_t33.h"

struct R8uT33StringRec *r8u_t33_0044c794(struct R8uT33StringRec *first, struct R8uT33StringRec *last, struct R8uT33StringRec *out)
{
  if (first != last)
  {
    do
    {
      if (out != 0)
      {
        s32 len = first->len;
        s32 i;
        GT_STORE_P(out->ptr , 0);
        out->len = len;
        if (len > 0)
        {
          GT_STORE_P(out->ptr , r8u_t33_alloc_0036061c((u32)len));
          if (out->len > 0)
          {
            for (i = 0; i < out->len; i++)
              GT_LOAD_P(u8, out->ptr)[i] = GT_LOAD_P(u8, first->ptr)[i];
          }
        }
        out->flag8 = first->flag8;
        out->flag9 = first->flag9;
        out->f_c = first->f_c;
      }
      first++;
      out++;
    }
    while (first != last);
  }
  return out;
}
