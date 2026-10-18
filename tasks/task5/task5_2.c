#include <stdio.h>

typedef union {
	unsigned num;
	struct {
		unsigned short sH;
		unsigned short fH;
	} h;

} Halfs;

unsigned long long karatsuba(unsigned x, unsigned y){
	Halfs ux, uy;
	ux.num = x;
	uy.num = y;

	unsigned a = ux.h.sH;
	unsigned b = ux.h.fH;
	unsigned c = uy.h.sH;
	unsigned d = uy.h.fH;
	
	unsigned long long ac = (unsigned long long)a*c;
	unsigned long long bd = (unsigned long long)b*d;
	unsigned long long abcd = (unsigned long long)(a+b)*(c+d);
	
	unsigned long long mid = abcd - ac - bd;
	return (bd << 32) + (mid << 16) + ac;

}


int main(void){
	unsigned num1;
	unsigned num2;
	
	scanf("%u", &num1);
	scanf("%u", &num2);
	printf("%llu", karatsuba(num1, num2));
	return 0;

}
