/* GT PSP EBOOT 0x0038ad84 - clear four words */
#include "r7_script.h"

void script_clear_quad_0038ad84(R7ScriptQuad *quad)
{
    quad->word[3] = 0;
    quad->word[0] = 0;
    quad->word[1] = 0;
    quad->word[2] = 0;
}
