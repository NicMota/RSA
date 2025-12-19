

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

long long modpow(long long a, long long e, long long mod)
{
    long long res = 1;
    a %= mod;

    while(e > 0)
    {
        if(e & 1)
            res = (long long)((__int128)res * a % mod);

        a = (long long)((__int128)a * a % mod);
        e >>= 1;
    }
    return res;
}


long long gcd(long long a, long long b)
{
    while(b != 0)
    {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int m_rabin(long long d)
{
    if(d < 4)
        return d == 2 || d == 3;

    int small_primes[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    for(int i = 0; i < 12; i++)
    {
        if(d == small_primes[i])
            return 1;
        if(d % small_primes[i] == 0)
            return 0;
    }

    long long q = d - 1;
    int k = 0;

    while((q & 1) == 0)
    {
        q >>= 1;
        k++;
    }

    for(int i = 0; i < 40; i++)
    {
        long long a = 2 + rand() % (d - 3);
        long long x = modpow(a, q, d);

        if(x == 1 || x == d - 1)
            continue;

        int composite = 1;
        for(int j = 1; j < k; j++)
        {
            x = (long long)((__int128)x * x % d);
            if(x == d - 1)
            {
                composite = 0;
                break;
            }
        }

        if(composite)
            return 0;
    }
    return 1;
}



int precypher(char *m)
{
    return 0;
}

long long find_prime_number(int N)
{
    long long prime = poww(10, N) + rand();
    if(prime % 2 == 0)
        prime++;

    while(1)
    {
        if(m_rabin(prime))
        {
            printf("achou primo: %lld\n", prime);
            return prime;
        }
        prime += 2;
    }
}



//euclides
long long modinv(long long e, long long phi)
{
    long long t = 0, newt = 1;
    long long r = phi, newr = e;

    while(newr != 0)
    {
        long long q = r / newr;

        long long temp_t = t;
        t = newt;
        newt = temp_t - (long long)((__int128)q * newt);

        long long temp_r = r;
        r = newr;
        newr = temp_r - q * newr;
    }

    if(r > 1) return -1;
    if(t < 0) t += phi;

    return t;
}

long long P(long long m, long long n, int e)
{
    return modpow(m, e, n);
}

long long S(long long m, long long n, long long f)
{
    return modpow(m, f, n);
}

long long str_to_num(char *s)
{
    long long r = 0;
    for(int i = 0; s[i]; i++)
        r = r * 256 + (unsigned char)s[i];
    return r;
}

void num_to_str(long long num, char *out)
{
    int i = 0;

    if(num == 0)
    {
        out[0] = '\0';
        return;
    }

    while(num > 0)
    {
        out[i++] = (char)(num % 256);
        num /= 256;
    }

    out[i] = '\0';

    // inverter a string
    for(int j = 0; j < i / 2; j++)
    {
        char tmp = out[j];
        out[j] = out[i - j - 1];
        out[i - j - 1] = tmp;
    }
}

int main()
{
    srand(time(NULL));

    char msg[100];scanf("%s",msg);
    
    long long m = str_to_num(msg);


    int size;
    scanf("%d", &size);

    long long p = find_prime_number(size/2);
    long long q = find_prime_number(size/2);

    while(p == q)
        q = find_prime_number(size/2);

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);

    int e = 65537;

    while(gcd(e, phi) != 1)
        e += 2;

    long long d = modinv(e, phi);

    if(d == -1)
    {
        printf("erro ao calcular inverso\n");
        return 0;
    }

    if(m >= n)
    {
        printf("mensagem muito grande\n");
        return 0;
    }

    long long c = P(m, n, e);
    long long dec = S(c, n, d);

    char recovered[100];
    char cypherstring[100];
    num_to_str(c, cypherstring);
    num_to_str(dec, recovered);

    printf("\nMensagem original: %s", msg);
    printf("\nCifrado : %lld", c);
    printf("\nCifrado (string) : %s",cypherstring);
    printf("\nDecifrado: %s\n", recovered);

    return 0;
}
