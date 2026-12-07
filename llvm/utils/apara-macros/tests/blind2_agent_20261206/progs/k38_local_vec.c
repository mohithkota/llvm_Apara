#include <apara_c.h>
typedef struct { ap_u128 a; ap_u256 b; long long x; } S;
long long out[8]; ap_u256 R; int n=3;
__attribute__((noinline)) void upd(S *s, ap_word k){ s->a[0]=ap_add_i64(s->a[0],k); s->a[1]=ap_xor_i64(s->a[1],s->b[3]); s->b[2]=ap_mul_i64(s->b[2],k|1); s->x=ap_dot_vi16(s->b[0],s->b[1]); }
__attribute__((noinline)) ap_word sumloc(void){ static long long buf[8] __attribute__((aligned(32))); for(int i=0;i<8;i++) buf[i]=i*0x10001LL; ap_u256 v=ap_ld_u256(buf+4); ap_u256 u=ap_ld_u256(buf); return ap_add_i64(v[1],u[2])^ap_dot_vi32(v[0],u[3]); }
int main(void){
  static S s; s.a[0]=1; s.a[1]=2; for(int i=0;i<4;i++) s.b[i]=0x0001000200030004LL*(i+1); s.x=0;
  static S t; t=s;
  for(int i=0;i<n;i++) upd(&s, i+5);
  out[0]=s.a[0]; out[1]=s.a[1]; out[2]=s.b[2]; out[3]=s.x; out[4]=t.a[0]; out[5]=sumloc(); R=s.b;
  return 0; }
