/* GT PSP EBOOT 0x0019f868 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00212654(float p0, float p1, void * p2, void * p3);
extern u32 r8u_call_00212708(void * p0, void * p1, u32 p2);
extern void r8u_call_00331254(u32 p0, u32 p1, u32 p2);
extern void r8u_call_003f1b28(u32 p0, u32 p1, void * p2);
extern void r8u_call_003f1b38(u32 p0, u32 p1, void * p2);

u32 r8u_fn_0019f868(float x, float y, u32 value, u8 * other)
{
    typedef struct { u32 begin, end, capacity; } Vector;
    Vector hits = { 0, 0, 0 };                          /* sp+4 */
    struct { u8 head[60]; Vector cells; u32 last; } query; /* sp+16, 0x4c bytes */
    u8 tag;
    u32 result;

    r8u_call_00212654(x, y, &query, other);
    result = r8u_call_00212708(&query, &hits, value);
    r8u_call_003f1b38(hits.begin, hits.end, &tag);
    if (hits.begin != 0) {
        r8u_call_00331254(hits.begin, ((s32)(hits.capacity - hits.begin) >> 2) << 2, 4);
    }
    r8u_call_003f1b28(query.cells.begin, query.cells.end, &tag);
    if (query.cells.begin != 0) {
        r8u_call_00331254(query.cells.begin, ((s32)(query.cells.capacity - query.cells.begin) >> 4) << 4, 4);
    }
    return result;
}
