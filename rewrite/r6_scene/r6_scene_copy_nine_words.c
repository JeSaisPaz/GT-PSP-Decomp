/* GT PSP EBOOT 0x0030557c - copy nine words in 4-word blocks followed by the last word. */
#include "r6_scene.h"

void r6_scene_copy_nine_words(R6SceneWords9 *dst, const R6SceneWords9 *src)
{
    u32 w0 = src->word[0];
    u32 w1 = src->word[1];
    u32 w2 = src->word[2];
    u32 w3 = src->word[3];

    dst->word[0] = w0;
    dst->word[1] = w1;
    dst->word[2] = w2;
    dst->word[3] = w3;
    w0 = src->word[4];
    w1 = src->word[5];
    w2 = src->word[6];
    w3 = src->word[7];
    dst->word[4] = w0;
    dst->word[5] = w1;
    dst->word[6] = w2;
    dst->word[7] = w3;
    dst->word[8] = src->word[8];
}
