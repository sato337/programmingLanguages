#include <stdio.h>
#include <stdlib.h>

int gcd(int a, int b){
        if (a == 0) return b;
        if (b == 0) return a;
        if (a == b) return a;


        if (((a & 1) == 0) && ((b & 1) == 0)){
                return gcd(a >> 1, b >> 1) << 1;
        } else if (((a & 1) == 0)&&((b & 1) == 1)){
                return gcd(a >> 1, b);
        } else if (((b & 1) == 0)&&((a & 1) == 1)) {
                return gcd(a, b >> 1);
        } else if (a > b){
                return gcd(a - b, b);
        } else if (a < b){
                return gcd(b - a, a);
        }      

}

int main(int argc, char *argv[]){
        int num1 = atoi(argv[1]);
        int num2 = atoi(argv[2]);
        printf("НОД(%d, %d) = %d", num1, num2,  gcd(num1, num2));
        return 0;
}
