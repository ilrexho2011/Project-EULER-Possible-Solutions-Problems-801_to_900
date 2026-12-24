#include <stdio.h>
#include <string.h> // for memset
#include <time.h>

typedef unsigned int uint;
typedef unsigned long long ull;

static const uint ORDER = 10000;

static const uint NFACMAX = 13000;
static uint __order[NFACMAX];
static uint size = 0;

static uint mod = 998244353;

static ull a000123[ORDER+1];
static ull a033485[ORDER+1];

static const uint N = 50000;
static uint phi[N+1];
static uint primes[N+1];

static void phi_sieve ()
{
	printf ("Totient sieve (%d)...\n", N);
	memset (primes, 0, N*sizeof (uint));
	for (uint i=2; i<=N; i++) {
		if (!primes[i]) {
			primes[++primes[0]] = i;
			phi[i] = i-1;
		}
		for (uint j=1, k=N/i; primes[j]<=k; j++) {
			uint t = i*primes[j];
			primes[t] = 1;
			if (i%primes[j]) {
				phi[t] = phi[i]*(primes[j]-1);
			} else {
				phi[t] = phi[i]*primes[j];
				break;
			}
		}
	}
}

static void set_oeis_A000123 ()
{
	printf ("Initializing A000123...\n");
	a000123[0] = 1;
	for (uint i=1; i<=ORDER; i++)
		a000123[i] = (a000123[i-1] + a000123[i/2])%mod;
}

static void set_oeis_A033485 ()
{
	printf ("Initializing A033485...\n");
	a033485[0] = 0;
	a033485[1] = 1;
	for (uint i=2; i<=ORDER; i++)
		a033485[i] = (a033485[i-1] + a033485[i/2])%mod;
	a033485[0] = 1; // needed
}

static uint solvedp ()
{
	static uint dp[NFACMAX+1][ORDER+1];

	for (uint order=0; order<=ORDER; order++)
		dp[size][order] = 0;

	for (uint i=0; i<=size; i++)
		dp[i][0] = 1;

	for (uint i=size-1; i>0; i--) {
		uint orderi = __order[i];
		for (uint order=0; order<=ORDER; order++) {
			uint sum = 0;
			for (uint x=0; x*orderi<=order; x++) {
				ull oeis = a000123[x/2];
				sum += oeis * dp[i+1][order-x*orderi] % mod;
				sum %= mod;
			}
			dp[i][order] = sum;
		}
	}

	uint i = 0;
	for (uint order=0; order<=ORDER; order++) {
		uint sum = 0;
		for (uint split=0; split<=order; split++) {
			ull oeis = a033485[split];
			sum += oeis * dp[i+1][order-split] % mod;
			sum %= mod;
		}
		dp[i][order] = sum;
	}

	return dp[0][ORDER];
}

void main ()
{
	uint start = time(NULL);

	// Compute degrees of Type-1 factors:
	printf ("Compute factors...\n");
	phi_sieve ();
	__order[0] = 1;
	size = 1;
	for (uint n=3; n<N; n+=2) {
		uint order = phi[n]/2;
		if (order<=ORDER) {
			if (size==NFACMAX) {
				printf (">>> ERROR: Not enough memory\n");
				throw;
			}
			__order[size] = order;
			size++;
		}
	}
	printf ("size = %d\n", size);

	// Initialize OEIS sequences:
	set_oeis_A000123 ();
	set_oeis_A033485 ();

	// Solve using DP:
	printf ("Running DP...\n");
	uint sum = solvedp ();
	printf ("S(%d) = %d\n", ORDER, sum); // 986262698
	printf ("%d sec\n", time(NULL)-start); // 66 sec
}
