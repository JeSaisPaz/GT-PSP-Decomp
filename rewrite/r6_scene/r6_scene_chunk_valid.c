/* GT PSP EBOOT 0x00328780 - validate a candidate chunk against its descriptor. */
#include "r6_scene.h"

u32 r6_scene_chunk_valid(R6SceneChunkDesc *desc, const R6SceneChunkCandidate *candidate)
{
    if (gt_ptr_misalign(candidate, 16) != 0)
        return 0;
    if (candidate < GT_LOAD_P(const R6SceneChunkCandidate, desc->lower))
        return 0;
    if (!(candidate < GT_LOAD_P(const R6SceneChunkCandidate, desc->upper)))
        return 0;
    if (!(candidate->word_00 < candidate->word_04))
        return 0;
    if (candidate->word_08 != 0xffffffffu || candidate->word_0c != 0xffffffffu)
        return 0;
    return 1;
}
