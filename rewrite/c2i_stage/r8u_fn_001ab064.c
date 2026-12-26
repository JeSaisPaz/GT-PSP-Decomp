/* GT PSP EBOOT 0x001ab064 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001780e4(u32 p0, void * p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_001f982c(void * p0);
extern u32 r8u_call_001f9934(void);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void * r8u_call_0035e344(u32 p0);
extern void * r8u_call_003f5104(void * p0, void * p1);
extern void * r8u_call_003f59bc(void * p0, void * p1, void * p2);
extern u8 r8u_data_004a10c4[];
extern u8 r8u_data_004cad68[];
extern u8 r8u_data_004cad78[];
extern u8 r8u_data_004cbd88[];
extern u8 r8u_fnaddr_003f6d84[];

void r8u_fn_001ab064(u32 value, u32 value2, s32 value3, u32 value4)
{
    u32 key;                                /* sp+0 */
    GT_PTR32(R8uV001ab064_2) target = 0; /* sp+4 */
    u32 entry[2];                           /* sp+8 */
    R8uMapMessage message = { 0 };          /* sp+16 */
    R8uV001ab064_3 *node;
    R8uV001ab064_4 *handler;

    (void)value;
    if (value3 == 1) {
        r8u_call_001a7370(&target, value2);
        GT_STORE_P(message.vtable, r8u_data_004cbd88);
        GT_STORE_P(message.leftmost, &message.color);
        GT_STORE_P(message.rightmost, &message.color);
        key = r8u_call_001f9934();
        node = r8u_call_003f5104(message.compare, &key);
        if (((void *)&message.color == node) || (key < node->f_10)) {
            entry[0] = key;
            entry[1] = 0;
            node = r8u_call_003f59bc(message.compare, node, entry);
        }
        handler = r8u_call_0035e344(0xc);
        GT_STORE_P(handler->f_0, r8u_data_004cad78);
        GT_STORE_P(handler->f_4, r8u_fnaddr_003f6d84);
        handler->f_8 = 0;
        GT_STORE_P(node->f_14, handler);
        GT_STORE_P(message.vtable, r8u_data_004cad68);
        r8u_call_00257a78(&message.subject, value4);
        if (target == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        r8u_call_001780e4(GT_LOAD_P(R8uV001ab064_2, target)->f_14, &message);
        GT_STORE_P(message.vtable, r8u_data_004cad68);
        r8u_call_002579ec(&message.subject);
        r8u_call_001f982c(&message);
        r8u_call_002579ec(&target);
    }
}
