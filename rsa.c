
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long poww(long x, long y)
{
  while(y!=0)
  {
    x *=x;
    y--;
  }
  return x;
}

int m_rabin(int d,int b)
{
    int temp = d-1;
    int k = 0;
    int q = 0;
    while(temp%2==0){
        temp = temp/2;
        k++;
    }

    q = (d-1)/poww(2,k);
    printf("d = 2^%d*%d",k,q);
    
    int not_one = 1;
    for(int i = 0; i < k;i++)
    {
        int a = (long) poww(b,poww(2,i)*q)%d;

        if(a!=1)
            not_one = 0 ;

        if(a==1 && (long) poww(b,poww(2,i-1)*q)%d == d-1)
            return 1;
        
    }
    if(not_one)
        return 1;

    return 0;
}

double P(int m,long n,int e)
{
    return (long) poww(m,e)%n;
}

int precypher(char *m)
{

}

long find_prime_number(int N)
{   
    long prime = (long )poww(10, N);
    
    int u = 0;
    // int temp_u = 0;
    // long temp_prime = 0;
    while(1){
        
        for(int i = 0; i<30;i++)
        {
            if(m_rabin(prime, i))
                u++;
        }
        if(u==30)
            return prime;
        // if(u>temp_u){
        //     temp_u = u;
        //     temp_prime = prime;
        // }
        prime++;
    }

    // return temp_prime; //strong pseudoprime
}

int main()
{
    srand(time(NULL));

    char *m;
    
    int size; scanf("%d", &size);

    long p = find_prime_number(size/2);
    long q = find_prime_number(size/2);

    long long n = p*q; // public key

    int o = (p-1)*(q-1);

    int e = 65537;

 




}