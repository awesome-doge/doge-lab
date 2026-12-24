// toy: the public Yasmarang generator (MicroPython, 2018) started from a small secret. Not a wallet, no BIP39, no real device.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
typedef struct{uint32_t pad,n,d;uint8_t dat;}Y;
static inline uint32_t y(Y*s){s->pad+=s->dat+s->d*s->n;s->pad=(s->pad<<3)+(s->pad>>29);s->n=s->pad|2;s->d^=(s->pad<<31)+(s->pad>>1);s->dat^=(char)s->pad^(s->d>>8)^1;return s->pad^(s->d<<5)^(s->pad>>18)^(s->dat<<1);}
static void key(uint32_t secret,uint32_t o[8]){Y s={0xeda4baba^secret,69,233,0};for(int i=0;i<8;i++)o[i]=y(&s);}
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int c,char**v){
 if(c<3||(!strcmp(v[1],"crack")&&c<4)){fprintf(stderr,"usage: toy show SECRET | toy dump COUNT | toy crack BITS SECRET\n");return 2;}
 if(!strcmp(v[1],"show")){uint32_t o[8];key(strtoul(v[2],0,0),o);for(int i=0;i<8;i++)printf("%08x",o[i]);puts("");return 0;}
 if(!strcmp(v[1],"dump")){long n=atol(v[2]);for(long k=0;k<n;k++){uint32_t o[8];key(k*2654435761u,o);fwrite(o,4,8,stdout);}return 0;}
 int bits=atoi(v[2]);uint32_t t[8],o[8];uint32_t sec=(uint32_t)(strtoull(v[3],0,0)&((1ull<<bits)-1));key(sec,t);double a=now();uint64_t k;for(k=0;k<(1ull<<bits);k++){key((uint32_t)k,o);if(!memcmp(o,t,32))break;}double b=now()-a;printf("bits %d found %llu want %u in %.3fs, %.1f M/s\n",bits,(unsigned long long)k,sec,b,(k+1)/b/1e6);}
