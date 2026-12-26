/* GT PSP EBOOT 0x0020ce90 - read a property bitfield and store it back. */
#include "r4_prop.h"

void r4_read_property_bits_0020ce90(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    u32 value = r4p_read_property_t(r4_data_004c99c0, 1, visitor, a3);
    R4PropFlags60 *obj = self;
    u32 flags = obj->flags;
    u32 bits = (flags & ~(0x00000001u << 17)) | ((value & 0x00000001u) << 17);
    (void)a2;
    obj->flags = bits;
}
