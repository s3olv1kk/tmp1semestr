#include <cstdio>
extern "C" int probe_alignment(int);
int main(){
    int regular=probe_alignment(0), shifted=probe_alignment(1);
    std::printf("RSP mod 16 before CALL: regular=%d shifted=%d\n",regular,shifted);
    return regular==0 && shifted==8 ? 0 : 1;
}
