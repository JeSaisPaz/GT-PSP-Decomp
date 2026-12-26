/* GT PSP EBOOT 0x0042a514 - translated from EBOOT decompilation */
#include "r8u_t31probe.h"

extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u32 r8u_call_003f4bd4(u32 p0, u32 p1);
extern void * r8u_call_0042a14c(void * p0, void * p1, void * p2);

void r8u_fn_0042a514(R8uV0042a514_0 * self, R8uV0042a514_0 * other, R8uV0042a514_0 * third)
{
    s32 tmp;
    s32 tmp2;
    R8uV0042a514_0 * ptr;
    R8uV0042a514_0 * ptr2;
    s32 tmp3;
    R8uV0042a514_0 * ptr3;
    s32 tmp4;
    s32 tmp5;
    u32 * ptr4;
    u32 ptr5[4];
    u32 * ptr6;
    s32 tmp6;
    s32 tmp7;
    s32 tmp8;
    u32 tmp9;

    if ((self != other) && (third != other)) {
        tmp8 =( (other) - (self)) >> 2;
        tmp3 =( (third) - (self)) >> 2;
        tmp7 = tmp3 - tmp8;
        if (tmp8 == tmp7) {
            r8u_call_0042a14c(self,other,other);
        }  else {
            tmp2 = r8u_call_003f4bd4(tmp3,tmp8);
            tmp = tmp8;
            tmp3 = tmp7;
            if (0 < tmp2) {
                tmp6 = 0;
                ptr6 = (void *)(((u32 *)third)+ -tmp8);
                tmp9 = (u32)(tmp8 < tmp7);
                ptr4 = (void *)(((u32 *)self)+ tmp7);
                do {
                    r8u_call_00257a78(ptr5,self);
                    ptr = self;
                    if (tmp9 == 0) {
                        tmp5 = tmp8 / tmp2 + -1;
                        tmp4 = 0;
                        ptr2 = self;
                        if (0 < tmp5) {
                            do {
                                tmp4 = tmp4 + 1;
                                ptr = (void *)(((u32 *)ptr2)+ tmp);
                                if (ptr2 < ptr6) {
                                    if (ptr2 != ptr) {
                                        r8u_call_00257ad8(ptr2,ptr->f_0);
                                    }
                                    ptr2 = ptr;
                                }
                                ptr = (void *)(((u32 *)ptr2)+ -tmp3);
                                if (ptr2 != ptr) {
                                    r8u_call_00257ad8(ptr2,ptr->f_0);
                                }
                                ptr2 = ptr;
                            }  while (tmp5 != tmp4);
                        }
                    }  else {
                        tmp5 = tmp7 / tmp2;
                        tmp4 = 0;
                        if (0 < tmp5) {
                            do {
                                tmp4 = tmp4 + 1;
                                ptr3 = (void *)(((u32 *)ptr)+ -tmp3);
                                ptr2 = ptr;
                                if (ptr4 < ptr) {
                                    if (ptr3 != ptr) {
                                        r8u_call_00257ad8(ptr,ptr3->f_0);
                                    }
                                    ptr2 = ptr3;
                                }
                                ptr = (void *)(((u32 *)ptr2)+ tmp);
                                if (ptr != ptr2) {
                                    r8u_call_00257ad8(ptr2,ptr->f_0);
                                }
                            }  while (tmp4 != tmp5);
                        }
                    }
                    if (ptr != (void *)ptr5) {
                        r8u_call_00257ad8(ptr,ptr5[0]);
                    }
                    self = (void *)(((u32 *)self)+ 1);
                    tmp6 = tmp6 + 1;
                    r8u_call_002579ec(ptr5);
                    ptr4 = (void *)(((u32 *)ptr4)+ 1);
                }  while (tmp2 != tmp6);
            }
        }
    }
    return;
}