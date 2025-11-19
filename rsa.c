#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>



int m_rabin(int d,int b)
{
    int temp = d-1;
    int k = 0;
    while(temp%2==0){
        temp = temp/2;
        k++;
    }
   
}

double P(int m,long n,int e)
{
    return (long) pow(m,e)%n;
}

int precypher(char *m)
{

}

long find_prime_number(int N)
{

}

int main()
{
    srand(time(NULL));

    char *m;
    
    int size; scanf("%d", &size);

    long p = find_prime_number(size/2);
    long q = find_prime_number(size/2);

    int n = p*q; // public key

    int o = (p-1)*(q-1);

    //choose e
    int e = rand()  % 11 + 3;
    printf("\ne = %d \n",e);




}