#define ENABLE_RNG (0)
#ifndef ENABLE_RNG
# error "guard A stopped the build"
#endif
#ifdef STRICT
# if !ENABLE_RNG
#  error "guard B stopped the build"
# endif
#endif
int main(void){return 0;}
