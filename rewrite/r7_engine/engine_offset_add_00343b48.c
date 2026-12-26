/* GT PSP EBOOT 0x00343b48 - add base plus 0x18 plus offset */
#include "r7_engine.h"

s32 engine_offset_add_00343b48(s32 base, s32 offset)
{
  return (base + 0x18) + offset;
}
