/* GT PSP EBOOT 0x001a8618 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a4c24(void * p0);
extern void r8u_call_001e0bc4(u32 p0, void * p1, u32 p2);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00346c54(void * p0, void * p1, u32 p2);
extern u32 r8u_scalar_00488c14;
extern u8 r8u_data_004a10a4[];

void r8u_fn_001a8618(float value, float value2, float value3, float value4, float value5, float value6, R8uV001a8618_2 * arg_ptr_6, void * value8, u32 value9, R8uV001a8618_1 * arg_ptr_9)
{
    int tmp = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    R8uV001a8618_4 * ptr = 0;
    R8uV001a8618_4 * ptr2 = 0;
    float tmp4 = 0;
    float tmp5 = 0;
    float tmp6 = 0;
    float tmp7 = 0;
    float tmp8 = 0;
    float from[2] = { 0 };
    float to[2] = { 0 };
    float end[2] = { 0 };
    u8 ptr3[32];
    float tail[8] = { 0 };
    float head[8] = { 0 };
    float edge[8] = { 0 };
    s32 tmp39 = 0;
    u8 * ptr4 = 0;
    void * tmp40 = 0;
    R8uV001a8618_4 * ptr5 = 0;


    tmp40 = value8;
    r8u_vcfn_001a8618_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_150), arg_ptr_6);
    tmp2 = 2;
    do {
        tmp = tmp2 != -1;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    ptr4 = 0;
    if (arg_ptr_9->f_0 != 0) {
        r8u_call_001e0bc4(arg_ptr_9->f_0,ptr3,0);
        arg_ptr_6->f_118 = 1;
        arg_ptr_6->f_11c = arg_ptr_9->f_0;
        ptr4 = ptr3;
    }
    tmp2 = 3;
    do {
        tmp = tmp2 != 0;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    tmp2 = 3;
    do {
        tmp = tmp2 != 0;
        tmp2 = tmp2 + -1;
    }  while (tmp);
    for (tmp2 = 3;
    tmp2 != 0;
    tmp2 = tmp2 + -1) {
    }
    tmp2 = (s32)value;
    if (value != 0.0f) {
        if (value == (float)tmp2) {
            if (value == 1.0f) {
                tmp2 = tmp2 + 1;
            }
        }  else {
            tmp2 = tmp2 + 1;
        }
        if (0 < tmp2) {
            tmp39 = 1;
            value2 = value2 * 0.5f;
            ptr5 = (void *)((void *)(((u8 *)tmp40)+ 8));
            do {
                ptr = ptr5;
                r8u_call_00346c54(from,tmp40,value9);
                tmp3 = 0;
                ptr2 = ptr;
                while( 1 ) {
                    tmp3 = tmp3 + 1;
                    if (tmp2 <= tmp3) {
                        tmp2 = arg_ptr_9->f_8;
                        goto label_001a8a74;
                    }
                    if (tmp3 == 0) break;
                    r8u_call_00346c54(to,ptr,value9);
                    if (tmp3 == tmp2 + -1) {
                        end[1] = ((float *)ptr)[-1] + (value - (float)tmp3) * (ptr2->f_4 - ((float *)ptr)[-1]);
                        end[0] = ((float *)ptr)[-2] + (value - (float)tmp3) * (ptr2->f_0 - ((float *)ptr)[-2]);
                        r8u_call_00346c54(to,end,value9);
                    }
                    tmp6 = to[0] - from[0];
                    tmp7 = to[1] - from[1];
                    tmp8 = r8u_sqrt(tmp6 * tmp6 + tmp7 * tmp7);
                    if (tmp8 != 0.0f) {
                        edge[4] = tmp7 * (value2 / tmp8);
                        edge[5] = tmp6 * (value2 / tmp8);
                        if (0.0f <= edge[4]) {
                            edge[4] = edge[4] + 1.0f;
                        }  else {
                            edge[4] = edge[4] - 1.0f;
                        }
                        if (tmp39 != 0) {
                            edge[2] = from[0] - edge[4];
                            edge[0] = edge[4] + from[0];
                            edge[3] = edge[5] + from[1];
                            edge[1] = from[1] - edge[5];
                        }
                        edge[6] = to[0] - edge[4];
                        edge[7] = edge[5] + to[1];
                        edge[4] = edge[4] + to[0];
                        edge[5] = to[1] - edge[5];
                        r8u_vcfn_001a8618_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_10c), arg_ptr_6, r8u_scalar_00488c14, 4, edge, ptr4, 0);
                        if ((tmp39 != 0) && (arg_ptr_9->f_8 != 0)) {
                            if (value5 == 0.0f) {
                                value5 = value2;
                            }
                            tmp4 = value5 * -(tmp6 / tmp8);
                            head[4] = value5 * -(tmp7 / tmp8);
                            tmp5 = tmp4 + from[0];
                            head[5] = head[4] + from[1];
                            tmp4 = tmp4 * value6;
                            head[4] = head[4] * value6;
                            head[7] = tmp4 + head[5];
                            head[0] = head[4] + from[0];
                            head[6] = tmp5 - head[4];
                            head[1] = from[1] - tmp4;
                            head[2] = from[0] - head[4];
                            head[3] = tmp4 + from[1];
                            head[4] = head[4] + tmp5;
                            head[5] = head[5] - tmp4;
                        }
                        if ((tmp3 == tmp2 + -1) && (arg_ptr_9->f_4 != 0)) {
                            if (value3 == 0.0f) {
                                value3 = value2;
                            }
                            tail[4] = value3 * (tmp7 / tmp8);
                            tmp6 = value3 * (tmp6 / tmp8);
                            tail[5] = tail[4] + to[1];
                            tmp7 = tmp6 + to[0];
                            tail[4] = tail[4] * value4;
                            tmp6 = tmp6 * value4;
                            tail[0] = tail[4] + to[0];
                            tail[6] = tmp7 - tail[4];
                            tail[7] = tmp6 + tail[5];
                            tail[1] = to[1] - tmp6;
                            tail[2] = to[0] - tail[4];
                            tail[3] = tmp6 + to[1];
                            tail[4] = tail[4] + tmp7;
                            tail[5] = tail[5] - tmp6;
                        }
                        tmp39 = 0;
                        from[0] = to[0];
                        edge[0] = edge[4];
                        from[1] = to[1];
                        edge[1] = edge[5];
                        edge[2] = edge[6];
                        edge[3] = edge[7];
                    }
                    ptr2 = (void *)(((float *)ptr2)+ 2);
                    ptr = (void *)(((float *)ptr)+ 2);
                }
            }  while( 1 );
        }
        tmp2 = arg_ptr_9->f_8;
        label_001a8a74: if (tmp2 != 0) {
            arg_ptr_6->f_118 = 1;
            tmp2 = arg_ptr_9->f_8;
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a10a4);
            }
            r8u_call_001e0bc4(tmp2,ptr3,0);
            arg_ptr_6->f_11c = arg_ptr_9->f_8;
            r8u_vcfn_001a8618_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_10c), arg_ptr_6, r8u_scalar_00488c14, 4, head, ptr3, 0);
        }
        if (arg_ptr_9->f_4 != 0) {
            arg_ptr_6->f_118 = 1;
            tmp2 = arg_ptr_9->f_4;
            if (tmp2 == 0) {
                r8u_call_00257b7c(r8u_data_004a10a4);
            }
            r8u_call_001e0bc4(tmp2,ptr3,0);
            arg_ptr_6->f_11c = arg_ptr_9->f_4;
            r8u_vcfn_001a8618_4(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_10c), arg_ptr_6, r8u_scalar_00488c14, 4, tail, ptr3, 0);
        }
        r8u_call_001a4c24(arg_ptr_6);
        r8u_vcfn_001a8618_5(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8618_3, arg_ptr_6->f_0)->f_154), arg_ptr_6);
    }
    return;
}