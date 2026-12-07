/* ap_lists.h -- the APARA-C name lists for the tests (same families as apara_c.h / BuiltinsAPARA.def). */
#define T_INT(M, op) M(op, i8) M(op, i16) M(op, i32) M(op, i64) M(op, u8) M(op, u16) M(op, u32) M(op, u64) M(op, i4) M(op, u4)
#define T_FLT(M, op) M(op, f4) M(op, f8) M(op, f16) M(op, f32) M(op, f64)
#define T_VEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32) \
                     M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define T_VEC3(M, op) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu8) M(op, vu16) M(op, vu32) M(op, vf4) M(op, vf8) M(op, vf16) M(op, vf32)
#define T_IVEC(M, op) M(op, vi4) M(op, vi8) M(op, vi16) M(op, vi32) M(op, vu4) M(op, vu8) M(op, vu16) M(op, vu32)
#define T_ALU(M) T_INT(M, add) T_INT(M, sub) T_INT(M, mul) T_INT(M, or) T_INT(M, and) T_INT(M, xor) \
                 T_INT(M, nor) T_INT(M, nand) T_INT(M, xnor)
#define T_CS(M, s) M(s, i8) M(s, i16) M(s, i32) M(s, i64) M(s, u8) M(s, u16) M(s, u32) M(s, u64) M(s, f4) M(s, f8) M(s, f16) M(s, f32) M(s, f64)
#define T_CAST(M) T_CS(M, i8) T_CS(M, i16) T_CS(M, i32) T_CS(M, i64) T_CS(M, u8) T_CS(M, u16) T_CS(M, u32) T_CS(M, u64) \
                  T_CS(M, i4) T_CS(M, u4) T_CS(M, f4) T_CS(M, f8) T_CS(M, f16) T_CS(M, f32) T_CS(M, f64)
#define T_VS(M, fd, fs) M(fd##4, fs##4) M(fd##8, fs##8) M(fd##16, fs##16) M(fd##32, fs##32)
#define T_VWD(M, fd, fs) M(fd##8, fs##4) M(fd##16, fs##8) M(fd##32, fs##16)
#define T_VNR(M, fd, fs) M(fd##4, fs##8) M(fd##8, fs##16) M(fd##16, fs##32)
#define T_VFAM(X, M) X(M, vi, vi) X(M, vi, vu) X(M, vi, vf) X(M, vu, vi) X(M, vu, vu) X(M, vu, vf) X(M, vf, vi) X(M, vf, vu) X(M, vf, vf)
#define T_MEMT(M) M(i8) M(i16) M(i32) M(i64) M(u8) M(u16) M(u32) M(u64) M(f8) M(f16) M(f32) M(f64)
#define T_CMOVT(M, c) M(c, i8) M(c, i16) M(c, i32) M(c, i64) M(c, u8) M(c, u16) M(c, u32) M(c, i4) M(c, u4) \
                      M(c, f4) M(c, f8) M(c, f16) M(c, f32) M(c, f64)
#define T_CMOV(M) T_CMOVT(M, eq) T_CMOVT(M, gt) T_CMOVT(M, lt) T_CMOVT(M, ge) T_CMOVT(M, le) T_CMOVT(M, ne)
