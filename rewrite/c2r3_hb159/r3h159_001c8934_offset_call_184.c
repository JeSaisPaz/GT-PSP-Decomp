/* GT PSP EBOOT 0x001c8934 - copy the held value at source + 0x184 into `self`; return self. */
#include "c2r3_hb159.h"
R3WordHolder *r3h159_001c8934_offset_call_184(R3WordHolder *self, R3Member184 *source)
{
    holder_copy_00272abc(self, &source->member);
    return self;
}
