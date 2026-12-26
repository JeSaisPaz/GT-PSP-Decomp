/* GT PSP EBOOT 0x001c8908 - copy the held value at source + 0x180 into `self`; return self. */
#include "c2r3_hb159.h"
R3WordHolder *r3h159_001c8908_offset_call_180(R3WordHolder *self, R3Member180 *source)
{
    holder_copy_00272abc(self, &source->member);
    return self;
}
