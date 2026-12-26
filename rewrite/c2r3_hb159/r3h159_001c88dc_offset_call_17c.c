/* GT PSP EBOOT 0x001c88dc - copy the held value at source + 0x17c into `self`; return self. */
#include "c2r3_hb159.h"
R3WordHolder *r3h159_001c88dc_offset_call_17c(R3WordHolder *self, R3Member17c *source)
{
    holder_copy_00272abc(self, &source->member);
    return self;
}
