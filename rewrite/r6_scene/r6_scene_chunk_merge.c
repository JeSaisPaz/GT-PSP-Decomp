/* GT PSP EBOOT 0x00327ee0 - merge an adjacent chunk when it is the expected one. */
#include "r6_scene.h"

R6SceneChunk *r6_scene_chunk_merge(void *owner, R6SceneChunk *chunk, R6SceneChunk *target)
{
    R6SceneChunk *next = (R6SceneChunk *)(void *)((u8 *)chunk + (chunk->size_flags & ~3u) + 4u);

    (void)owner;
    if (next == target) {
        chunk->size_flags = chunk->size_flags + next->size_flags + 4u;
        chunk->field_04 = next->field_04;
    } else {
        chunk = 0;
    }
    return chunk;
}
