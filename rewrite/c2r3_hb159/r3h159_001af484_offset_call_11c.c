/* GT PSP EBOOT 0x001af484 - copy the held value at source + 0x11c into `self`; return self. */
#include "c2r3_hb159.h"
R3WordHolder *r3h159_001af484_offset_call_11c(R3WordHolder *self, R3Member11c *source)
{
    holder_copy_001ff7a4(self, &source->member);
    return self;
}
