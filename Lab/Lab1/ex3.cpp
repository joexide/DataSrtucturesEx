#include <stdio.h>

int main() {
    int start, end, t = 0; 

    if (scanf("%d %d", &start, &end) == 2) {
        for (int i = start; i <= end; i++) {
            int n = i;
            if (n < 0) n = -n;
            
            while (n > 0) {
                t += (n % 10);
                n /= 10;              
            }
        }
        printf("%d \n", t);
    }

    return 0;
}