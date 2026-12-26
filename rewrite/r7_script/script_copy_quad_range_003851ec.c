/* GT PSP EBOOT 0x003851ec - copy 16-byte records between two range ends */
#include "r7_script.h"

R7ScriptQuad *script_copy_quad_range_003851ec(R7ScriptQuad *first, R7ScriptQuad *end, R7ScriptQuad *dest)
{
    u32 w1;
    u32 w2;
    u32 w3;

    while (first != end) {
        if (dest != 0) {
            w1 = first->word[1];
            w2 = first->word[2];
            w3 = first->word[3];
            dest->word[0] = first->word[0];
            dest->word[1] = w1;
            dest->word[2] = w2;
            dest->word[3] = w3;
        }
        first++;
        dest++;
    }
    return dest;
}
