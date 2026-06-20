#include <iostream>
#include "MMATH.H"
#include "Example_PQ.h"
void BinLPowMod(M_LONG x, M_LONG k, M_LONG N, M_LONG M);
void PrintLong(M_LONG N);
int twoBase(M_LONG x, M_LONG k, M_LONG M, M_LONG M1, M_LONG mod);
int RSA();
int main()
{
	M_LONG x = { 1,2 };
	M_LONG k = { 1 };
	M_LONG mod = { 2,1,1 };
	M_LONG M, M1;
	printf("\tTest 1: Binary Exponentiation with base 2\n");
	int Twores = twoBase(x,k,M,M1,mod);
	printf("\tTest 2: RSA Encryption\n");
	int RSAres = RSA();
	printf("\n\tTotal results\n");
	printf("Exponentiation Test end with %d errors! \n", Twores);
	printf("RSA Test end with %d errors! \n", RSAres);
	return 0;

}

void BinLPowMod(M_LONG x, M_LONG k, M_LONG N, M_LONG M)
{
	int word, bit;
	M_LONG res, q;
	DIGIT CurW;
	word = k[0];
	while (k[word] == 0 && word > 1)
		word--;
	k[0] = word;

	if (k[0] <= 1 && k[1] == 0)
	{
		M[0] = 1; M[1] = 1;
		return;
	}
	CurW = k[word];
	for (bit = 31; (CurW & (1 << bit)) == 0 && bit > 0;bit--);
	bit--;
	m_copy(M, x);
	for (;word >= 1;word--, CurW = k[word])
	{
		for (;bit >= 0;bit--)
		{
			m_sqr(M, res);
			m_div(res, N, q, M);
			if (CurW & (1 << bit))
			{
				m_mul(M, x, res);
				m_div(res, N, q, M);
			}
		}
		bit = 31;
	}
}
void PrintLong(M_LONG N)
{
	int word = N[0];
	while (word > 1 && N[word] == 0)
	{
		--word;
	}
	N[0] = word;
	for (int i = word; i > 0; --i)
	{
		printf("%08X ", N[i]);
	}
	printf("\n");
}
int twoBase(M_LONG x, M_LONG k, M_LONG M, M_LONG M1, M_LONG mod)
{
	int res = 0;
	for (int i = 0; i <= 10; i++)
	{
		k[1] = i;
		BinLPowMod(x, k, mod, M);
		printf("%02u) %u ^ %02u mod N = %4u; \n", i + 1, x[1], k[1], M[1]);
		m_blockpowmod(x, k, mod, M1);
		if (m_cmp(M, M1))
		{
			printf("ERROR 1 (k = %d)\n", k[1]);
			res++;
		}
	}
	return res;
}
int RSA()
{
	M_LONG N, FN, E, D, output, M1;
	M_LONG M = { 3, 0x123456, 0x123456, 0x123456 };
	srand(time(NULL));

	printf("Message to encrypt: ");
	PrintLong(M);
	m_mul(P, Q, N);
	P[1]--; Q[1]--;
	m_mul(P, Q, FN);
	do
	{
		m_rand(E, FN[0] - 1);
		E[1] |= 1;
	} while (m_inv(E, FN, D) || m_cmp(E, D) == 0);
	BinLPowMod(M, E, N, output);
	BinLPowMod(output, D, N, M1);
	if (!m_cmp(M, M1))
	{
		printf("Success! Decrypted message:");
		PrintLong(M1);
		return 0;
	}
	else
	{
		printf("\nError! Decrypted message doesn`t match the original!\n");
		return 1;
	}
}