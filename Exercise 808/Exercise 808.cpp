
#include <stdio.h>
#include <math.h>
#include <time.h>

typedef unsigned int uint;
typedef unsigned long long ull;

// Defined externally:
extern uint *Sieve (uint low, uint high, uint *nprimes);
extern bool is_prime (ull n);

// Timer:
static uint start = time (NULL);

// Generate prime list:
static uint nprimes;
static uint *primes = Sieve (2, 1e8, &nprimes);

// Check if reversible prime square:
static bool reversible (ull n)
{
	// Split into digits:
	uint dig[64];
	uint ndig = 0;
	while (n) {
		dig[ndig++] = n%10;
		n/=10;
	}
	// Disqualify palindromes:
	bool pal = true;
	for (uint i=0; i<ndig/2; i++) {
		if (dig[i]!=dig[ndig-1-i]) {
			pal = false;
			break;
		}
	}
	if (pal)
		return false;
	// Construct reverse number:
	for (uint i=0; i<ndig; i++) {
		n = 10*n + dig[i];
	}
	// Check if square of prime:
	ull root = (ull)sqrt ((double)n);
	if (root*root!=n)
		return false;
	return is_prime (root);
}

// Main program:
void main ()
{
	ull sum = 0;
	uint num = 0;
	for (uint i=0; i<nprimes; i++) {
		ull p = primes[i];
		ull square = p*p;
		if (reversible (square)) {
			printf ("square = %lld (%lld)\n", square, p);
			sum += square;
			num++;
			if (num==50)
				break;
		}
	}
	printf ("ans = %lld\n", sum);
	printf ("Time = %d sec\n", time(NULL)-start);
}
