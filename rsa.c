

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long poww(long x, long y)
{
    long long result = 1;

    while(y!=0)
    {
        if(y&1)
            result *= x;

        x*=x;
        y>>=1;
    }
    return result;
}

long long modpow(long long a, long long e, long long mod) {
    long long res = 1;
    a %= mod;
    while (e > 0) {
        if (e & 1)
            res = (res * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return res;
}

int m_rabin(long long d,int b)
{
    long long q = d-1;
    int k = 0;


    while(q%2==0){
        q/=2;
        k++;
    }

 
    
    long long x = modpow(b, q, d);

    if(x==1 || x==d-1)
        return 1;

    for(int i = 1; i<k; i++)
    {
        x = (x*x) % d;
        if(x==d-1)
            return 1;
    }

    return 0;

}


int precypher(char *m)
{
    return 0;
}

long find_prime_number(int N)
{   
    long long prime = (long)  poww(10, N) * (rand() % 3 + 1);
    

    int u = 0;
    // int temp_u = 0;
    // long temp_prime = 0;

    //maybe change it to do only until 3ln(N)
    while(1){
        u = 0;
        for(int i = 1; i<=30;i++)
        {
            if(m_rabin(prime, i))
                u++;
        }
        if(u==30){
            printf("\nachou primo!! %lld\n",prime);
            return prime;
        }
        // if(u>temp_u){
        //     temp_u = u;
        //     temp_prime = prime;
        // }

        prime++;
    }
  
    // return temp_prime; //strong pseudoprime
}

long long P(int m,long n,int e)
{
    return modpow(m,e,n);
}

long long S(int m, long long n, long long f)
{
       return modpow(m,f,n);
}

int main()
{
    srand(time(NULL));

    char m[100];   scanf(" %s",m);
 
    
    int size; scanf(" %d", &size);

    long p = find_prime_number(size/2);
    long q = find_prime_number(size/2);

    while(p==q)
        p = find_prime_number(size/2);

    long long n = p*q; // public key

    long long o = (p-1)*(q-1);

    int e = 65537;

    printf("\ncyphertext: \n%lld",P(atoi(m),n,e));

 




}