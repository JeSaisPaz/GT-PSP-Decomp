/* GT PSP EBOOT 0x0034d400 - determinant of a row-major 4x4 matrix passed as 16 floats */
#include "r7_stream.h"

float stream_det4x4_0034d400(float m00, float m01, float m02, float m03,
                              float m10, float m11, float m12, float m13,
                              float m20, float m21, float m22, float m23,
                              float m30, float m31, float m32, float m33)
{
    return (((((((m00 * m11) - (m10 * m01)) * ((m22 * m33) - (m32 * m23)))
              - (((m00 * m21) - (m01 * m20)) * ((m33 * m12) - (m32 * m13))))
             + (((m00 * m31) - (m01 * m30)) * ((m23 * m12) - (m22 * m13))))
            + (((m10 * m21) - (m11 * m20)) * ((m33 * m02) - (m32 * m03))))
           - (((m10 * m31) - (m11 * m30)) * ((m23 * m02) - (m22 * m03))))
          + (((m20 * m31) - (m21 * m30)) * ((m13 * m02) - (m12 * m03)));
}
