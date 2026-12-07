import random, sys
INT=['i4','i8','i16','i32','i64','u4','u8','u16','u32','u64']
ALU=['add','sub','mul','and','or','xor','nor','nand','xnor']
VT=['vi8','vi16','vi32','vu8','vu16','vu32']
RT=['vi4','vi8','vi16','vi32','vu4','vu8','vu16','vu32']
CM=['eq','gt','lt','ge','le','ne']
LT=[('i8',1),('i16',2),('i32',4),('i64',8),('u8',1),('u16',2),('u32',4),('u64',8)]
def gen(seed):
    R=random.Random(seed)
    N=R.choice([48,64,96,100])
    o=['#include <apara_c.h>',f'#define N {N}',
       f'static const unsigned long long TI[16]={{{",".join("0x%xULL"%R.getrandbits(64) for _ in range(16))}}};',
       f'unsigned char A[N*8] __attribute__((aligned(8))); unsigned char B[N*8] __attribute__((aligned(8))); long long O[N]; long long P[N]; long long ACC[8]; int ntrip={R.choice([N,N-3,N//2,37,0,1])};',
       'int main(void){','  for(int i=0;i<N*8;i++){ A[i]=(unsigned char)(TI[i&15]>>((i*5)&56)) ^ (unsigned char)i; B[i]=(unsigned char)(TI[(i>>3)&15]>>((i*3)&56)) + (unsigned char)(i*7); }']
    nl=R.randint(2,4)
    for L in range(nl):
        t,w=R.choice(LT); t2,w2=R.choice(LT)
        stp=R.choice([1,1,2,-1,-2]) 
        if stp>0: base=0; trip=f'ntrip' if R.random()<0.5 else str(R.randint(5,min(N-1,(N*8)//(w*stp)-1)))
        else: base=(N*8)-max(w,w2)*0; trip=str(R.randint(5,min(N-1,(N*8)//(w*2)-2)))
        mt=R.random()<0.5
        o.append(f'  {{ long long ixa = {base if stp>0 else (N*8-w)}, ixb = {0 if R.random()<0.5 else 8*R.randint(0,3)}; ap_word s0=1,s1={R.randint(0,9)};')
        trip_expr=trip
        if trip=='ntrip': trip_expr='(ntrip < %d ? ntrip : %d)'%(min(N-1,(N*8)//(w*max(1,abs(stp)))-1),min(N-1,(N*8)//(w*max(1,abs(stp)))-1))
        o.append(f'    for(int j=0;j<{trip_expr};j++){{')
        o.append(f'      ap_word x=ap_ldpi_{t}(A,&ixa,{stp}); ap_word y=ap_ld_{t2}(B+((j*{w2})&{(N*8//w2-1) if False else 63}));')
        for _ in range(R.randint(2,5)):
            k=R.random(); a=R.choice(['x','y','s0','s1']); b=R.choice(['x','y','s0','s1']); d=R.choice(['x','y','s0','s1'])
            if k<0.35: o.append(f'      {d}=ap_{R.choice(ALU)}_{R.choice(INT)}({a},{b});')
            elif k<0.5: o.append(f'      {d}=ap_{R.choice(["vadd","vsub","vmul"])}_{R.choice(VT)}({a},{b});')
            elif k<0.6: o.append(f'      {d}=ap_dot_acc_{R.choice(RT)}({d},{a},{b});')
            elif k<0.7: o.append(f'      {d}=ap_cmov_{R.choice(CM)}_{R.choice(INT[:9])}({a},{b},{d});')
            elif k<0.78: o.append(f'      {d}=ap_vreduce_{R.choice(["add","max","min"])}_{R.choice(RT)}({a});')
            elif k<0.85: o.append(f'      {d}=ap_addi_{R.choice(INT)}({a},{R.randint(-50,50)});')
            elif k<0.9: o.append(f'      if(({a}&1)==0) {d}=ap_add_i64({d},{b}); else {d}=ap_xor_i64({d},{b});')
            else: o.append(f'      {d}=ap_{R.choice(["shl","shr"])}_{R.choice(INT)}({a},({b})&7);')
        if R.random()<0.5: o.append(f'      O[j]=s0; P[j]=ap_add_i64(s1,x);')
        else: o.append(f'      ap_st_i64(&O[j],ap_xor_i64(s0,x)); ap_st_i64(&P[j],y);')
        o.append('    }')
        o.append(f'    ACC[{L}]=s0; ACC[{L+4}]=ap_xor_i64(s1,ixa^ixb); }}')
    o.append('  return 0; }')
    return '\n'.join(o)+'\n'
for s in range(int(sys.argv[1]),int(sys.argv[2])):
    open(f'progs/s{s:03d}.c','w').write(gen(s))
