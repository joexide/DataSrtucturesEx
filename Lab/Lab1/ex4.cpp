#include <stdio.h>

int main() {
    int n, o, rev = 0, rem;
   if (scanf("%d", &n) == 1) {
        o = n; 
    while (n > 0) {
            rem = n % 10;           
            rev = rev * 10 + rem; 
            n /= 10;                       
        }
      if (o == rev) {
            printf("%d is a palindrome.\n", o);
        } else {
            printf("%d is not a palindrome.\n", o);
        }
    }
}