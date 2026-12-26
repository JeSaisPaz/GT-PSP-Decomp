/* GT PSP EBOOT 0x00184d50 - keyword property "string": a string becomes the target text slot. */
#include "c2r3_props.h"
void r3pr_00184d50_keyword_text(R3PropsKeywordTextOwner *owner, R3PropsParser *parser)
{
    r3_props_keyword_text(owner, parser);
}
