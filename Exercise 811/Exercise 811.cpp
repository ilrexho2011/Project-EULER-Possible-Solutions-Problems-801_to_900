typedef cpp_int t_puznum;


void get_pow_bitlocs (t_puznum n, int m, t_puznum *bitpos, int &nbitpos)
{   int i;
	int j;
	t_puznum coeff;
	int coeff_bits [100];
	int n_coeff_bits;


	nbitpos = 0;
	for (i = 0; i <= m; i++)
	{   coeff = combin_table [m] [i];
		std::cout << "coeff " << coeff << "\n";
		for (n_coeff_bits = 0; coeff > 0; n_coeff_bits++)
		{   coeff_bits [n_coeff_bits] = (int) (coeff % 2);
			std::cout << "bit " << n_coeff_bits << " " << coeff_bits [n_coeff_bits] << "\n";
			coeff = coeff / 2;
		}
		n_coeff_bits--;
		while (n_coeff_bits >= 0)
		{   if (coeff_bits [n_coeff_bits])
			{   bitpos [nbitpos++] = n_coeff_bits + n * (m - i);
			}
			n_coeff_bits--;
		}
	}


	/* append -1 to make end of list processing easier; do not use this 1.
	 * don't include it in nbitpos
	 */

	bitpos [nbitpos] = -1;

	std::cout << "nbitpos " << nbitpos << "\n";
	for (i = 0; i < nbitpos; i++)
	{   std::cout << "bitpos " << bitpos [i] << "\n";
	}
}
void solve_puz ()
{   t_puznum b_input;
	int puz_pow;
	t_puznum puz_mod;

	int n_b_input_bits;
	t_puznum *b_input_bit_locs;
	t_puznum nzeroes;
	int nones;
	int ibit;
	t_puznum *f_8_5_3_pows;
	t_puznum result;
	int i;

	/* there can be up to 63 sets of 1's each up to comb(62,31) which is ~4e17 or ~2^59 so a very loose upper
	 * bound on the number of 1's is 63 * 60. So lets round up to 10000.
	 */

	b_input_bit_locs = new t_puznum [10000];

	b_input = a_to_pn ((char *) "100000000000031");
	puz_pow = 62;
	puz_mod = a_to_pn ((char *) "1000062031");

//	b_input = 5;
//	puz_pow = 5;

	std::cout << "puzzle " << b_input << " " << puz_pow << " " << puz_mod << "\n";

	get_pow_bitlocs (b_input, puz_pow, b_input_bit_locs, n_b_input_bits);

	f_8_5_3_pows = new t_puznum [n_b_input_bits + 1];
	f_8_5_3_pows [0] = 1;
	for (i = 1; i <= n_b_input_bits; i++)
	{
		f_8_5_3_pows [i] = (f_8_5_3_pows [i - 1] * 5 + 3) % puz_mod;
	}

	result = 1;
	for (ibit = 0; ibit < n_b_input_bits; ibit++)
	{   if (b_input_bit_locs [ibit + 1] != b_input_bit_locs [ibit] - 1)
		{	nones = ibit + 1;
			nzeroes = b_input_bit_locs [ibit] - b_input_bit_locs [ibit + 1] - 1;
			result = (result * powmod (f_8_5_3_pows [nones], nzeroes, puz_mod)) % puz_mod;

			std::cout << "ones " << nones << " zeroes " << nzeroes << "\n";
		}

	}

	std::cout << "result " << result << "\n";
}
