#include <stdio.h>
#include <math.h>
#include <algorithm>

typedef unsigned int uint;

static const double pi = 4*atan(1.);

//static const uint N = 1; // 1 of 1!
//static const uint N = 2; // 4 of 3!
//static const uint N = 3; // 66 of 5!
//static const uint N = 4; // 2416 of 7!
static const uint N = 5; // 156190 of 9! (0 sec)
//static const uint N = 6; // 15724248 of 11! (33 sec)
// Numerators: https://oeis.org/A025585!

struct POINT {
	double x;
	double y;
	POINT (double x=0, double y=0) : x(x), y(y) {}
	POINT (uint iphi) {
		const double nphi = 2*N;
		double phi = iphi/nphi*2*pi;
		x = cos (phi);
		y = sin (phi);
	}
};

static POINT points[2*N+1];

struct SEG {
	POINT a;
	POINT b;
	SEG (uint ia=0, uint ib=0) : a(points[ia]), b(points[ib]) {}
	int cross (const SEG &seg) {
		double a1x = a.x, b1x = b.x;
		double a1y = a.y, b1y = b.y;
		double a2x = seg.a.x, b2x = seg.b.x;
		double a2y = seg.a.y, b2y = seg.b.y;
		double a11 = b1x-a1x;
		double a12 = a2x-b2x;
		double a21 = b1y-a1y;
		double a22 = a2y-b2y;
		double b1 = a2x-a1x;
		double b2 = a2y-a1y;
		double det = a11*a22 - a21*a12;
		if (det==0)
			return 0;
		double mu = (b1*a22 - b2*a12)/det;
		if (mu<0 || mu>1)
			return 0;
		double nu = (a11*b2 - a21*b1)/det;
		if (nu<0 || nu>1)
			return 0;
		return det>0 ? 1 : -1;
	}
};

void main ()
{
	// Set points:
	for (uint iphi=0; iphi<=2*N; iphi++)
		points[iphi] = POINT (iphi);

	// Permutations:
	uint perm[2*N];
	for (uint i=0; i<2*N; i++)
		perm[i] = i;
	uint id = 0;
	uint nsep = 0;
	do {
		SEG segs [2*N];
		id++;
		uint prevR = perm[0];
		uint prevB = perm[1];
		for (uint iperm=2; iperm<2*N; iperm+=2) {
			uint nextR = perm[iperm];
			uint nextB = perm[iperm+1];
			segs[iperm-2] = SEG (prevR, nextR);
			segs[iperm-1] = SEG (prevB, nextB);
			prevR = nextR;
			prevB = nextB;
		}
		segs[2*N-2] = SEG (prevR, perm[0]);
		segs[2*N-1] = SEG (prevB, perm[1]);

		int sum = 0;
		for (uint iseg=1; iseg<2*N; iseg++) {
			for (uint jseg=0; jseg<iseg; jseg++) {
				if (jseg%2==iseg%2)
					continue;
				sum += segs[iseg].cross (segs[jseg]);
			}
		}

		if (sum==0) {
			nsep++;
			if (nsep%10000==0)
				printf ("%d(%d)\n", id, nsep);
		}
	} while (std::next_permutation (perm+1, perm+2*N));

	printf ("nsep = %d of %d (%.10f)\n", nsep, id,
			(double)nsep/(double)id);
}
