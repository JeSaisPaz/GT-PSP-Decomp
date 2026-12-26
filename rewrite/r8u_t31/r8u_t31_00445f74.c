/* GT PSP EBOOT 0x00445f74 - copy constructs a range of 0xf0-byte elements */
#include "r8u_t31.h"

/* The EBOOT reads and writes the first 0xd0 bytes with lwl/lwr: the elements need no alignment. */
typedef struct __attribute__((packed, may_alias)) {
  u32 word[0x3c];
} Item_00445f74;

GenObj_t31_arg2_8b49cc *r8u_t31_00445f74(GenObj_t31_arg0_8f603e *object, u32 *object2, GenObj_t31_arg2_8b49cc *object3, u32 value4)
{
  const Item_00445f74 *in = (void *) object;
  const Item_00445f74 *end = (void *) object2;
  Item_00445f74 *out = (void *) object3;
  s32 i;
  (void) value4;
  for (; in != end; in++, out++)
  {
    if (out == 0)
      continue;
    for (i = 0; i < 0x3c; i++)
      out->word[i] = in->word[i];
  }
  return (void *) out;
}
