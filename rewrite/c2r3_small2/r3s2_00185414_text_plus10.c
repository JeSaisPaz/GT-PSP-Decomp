/* GT PSP EBOOT 0x00185414 - return the localized-text member address +0x10 after the null check. */
#include "c2r3_small2.h"

u8 *r3s2_00185414_text_plus10(R3SmallTextOwner *owner)
{
    R3SmallText *text = GT_LOAD_P(R3SmallText, owner->text_1e0);
    if (text == 0)
        r3_small2_assert_00257b7c(r3_small2_text_0049f9b4);
    return r3_small2_text_001c7f70(text);
}
