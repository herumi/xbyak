#include <stdio.h>
#include <string.h>
#include <string>
#include <xbyak/xbyak.h>
#include <xbyak/xbyak_util.h>
#include <cybozu/inttype.hpp>
#include <cybozu/test.hpp>
#include <algorithm>

using namespace Xbyak;

CYBOZU_TEST_AUTO(setSize)
{
	struct Code : Xbyak::CodeGenerator {
		Code() : Xbyak::CodeGenerator(4096)
		{
			setSize(4095);
			db(1);
			size_t size = getSize();
			CYBOZU_TEST_EQUAL(size, 4096u);
			CYBOZU_TEST_NO_EXCEPTION(setSize(size));
			CYBOZU_TEST_EXCEPTION(db(1), Xbyak::Error);
		}
	} code;
}

#ifdef XBYAK64
CYBOZU_TEST_AUTO(badSSE)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(paddd(xm16, xm1), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(pslld(xm16, 1), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(movapd(xm16, xm1), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(movhpd(xm16, ptr[eax]), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(pextrb(eax, xm16, 1), Xbyak::Error);

			CYBOZU_TEST_EXCEPTION(lddqu(xm16, ptr[rax]), Error);
			CYBOZU_TEST_EXCEPTION(maskmovdqu(xm16, xm1), Error);
			CYBOZU_TEST_EXCEPTION(maskmovq(xm16, xm1), Error);
			CYBOZU_TEST_EXCEPTION(movapd(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movaps(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movd(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movd(xm16, ptr[rax]), Error);
			CYBOZU_TEST_EXCEPTION(movd(eax, xm16), Error);
			CYBOZU_TEST_EXCEPTION(movd(xm16, eax), Error);
			CYBOZU_TEST_EXCEPTION(movdq2q(mm1, xm16), Error);
			CYBOZU_TEST_EXCEPTION(movdqa(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movdqu(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movhlps(xm16, xm1), Error);
			CYBOZU_TEST_EXCEPTION(movlhps(xm16, xm1), Error);
			CYBOZU_TEST_EXCEPTION(movmskpd(rax, xm16), Error);
			CYBOZU_TEST_EXCEPTION(movmskps(rax, xm16), Error);
			CYBOZU_TEST_EXCEPTION(movntdq(ptr[rax], xmm16), Error);
			CYBOZU_TEST_EXCEPTION(movntdqa(xm16, ptr[rax]), Error);
			CYBOZU_TEST_EXCEPTION(movntpd(ptr[rax], xmm16), Error);
			CYBOZU_TEST_EXCEPTION(movntps(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movntq(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movq(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movq(xm16, ptr[rax]), Error);
			CYBOZU_TEST_EXCEPTION(movq(rax, xm16), Error);
			CYBOZU_TEST_EXCEPTION(movq(xm16, rax), Error);
			CYBOZU_TEST_EXCEPTION(movq2dq(xm16, mm1), Error);
			CYBOZU_TEST_EXCEPTION(movsd(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movss(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movupd(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(movups(ptr[rax], xm16), Error);
			CYBOZU_TEST_EXCEPTION(extractps(ptr[rax], xm16, 3), Error);
			CYBOZU_TEST_EXCEPTION(pextrb(ptr[rax], xm16, 3), Error);
			CYBOZU_TEST_EXCEPTION(pextrd(ptr[rax], xm16, 3), Error);
			CYBOZU_TEST_EXCEPTION(pextrw(ptr[rax], xm16, 3), Error);
			CYBOZU_TEST_EXCEPTION(pmovmskb(eax, xm16), Error);
			CYBOZU_TEST_EXCEPTION(vsm3msg1(xm16, xm1, xm2), Error); // VEX only
		}
	} code;
}
#endif

CYBOZU_TEST_AUTO(vmovhl_mem)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// the source of vmov{h,l}{pd,ps} must be memory
			CYBOZU_TEST_EXCEPTION(vmovhpd(xmm1, xmm2), Error);
			CYBOZU_TEST_EXCEPTION(vmovhps(xmm1, xmm2), Error);
			CYBOZU_TEST_EXCEPTION(vmovlpd(xmm1, xmm2), Error);
			CYBOZU_TEST_EXCEPTION(vmovlps(xmm1, xmm2), Error);
			CYBOZU_TEST_EXCEPTION(vmovhpd(xmm1, xmm2, xmm3), Error);
			CYBOZU_TEST_EXCEPTION(vmovhps(xmm1, xmm2, xmm3), Error);
			CYBOZU_TEST_EXCEPTION(vmovlpd(xmm1, xmm2, xmm3), Error);
			CYBOZU_TEST_EXCEPTION(vmovlps(xmm1, xmm2, xmm3), Error);
			CYBOZU_TEST_NO_EXCEPTION(vmovhpd(xmm1, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovhps(xmm1, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovlpd(xmm1, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovlps(xmm1, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovhpd(xmm1, xmm2, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovhps(xmm1, xmm2, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovlpd(xmm1, xmm2, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vmovlps(xmm1, xmm2, ptr[eax]));
		}
	} code;
}

CYBOZU_TEST_AUTO(no_mask)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// T_NO_MASK : opmask is not supported
			CYBOZU_TEST_EXCEPTION(vmovhpd(xmm1|k1, xmm2, ptr[eax]), Error);
			CYBOZU_TEST_EXCEPTION(vaesenc(zmm1|k1, zmm2, zmm3), Error);
			CYBOZU_TEST_NO_EXCEPTION(vaesenc(zmm1, zmm2, zmm3));
			CYBOZU_TEST_NO_EXCEPTION(vaddps(zmm1|k1, zmm2, zmm3));
		}
	} code;
}

CYBOZU_TEST_AUTO(no_sae)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// sae is not supported
			CYBOZU_TEST_EXCEPTION(vpopcntd(zmm1, zmm2|T_sae), Error);
			CYBOZU_TEST_EXCEPTION(vgf2p8mulb(zmm1, zmm2, zmm3|T_sae), Error);
			CYBOZU_TEST_NO_EXCEPTION(vpopcntd(zmm1, zmm2));
		}
	} code;
}

// mov eax|ax|al, [moffs] and mov [moffs], eax|ax|al
CYBOZU_TEST_AUTO(mov_moffs)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
#ifdef XBYAK64
			void *p = (void*)0x123456789;
			mov(al, ptr[p]);
			mov(ax, ptr[p]);
			mov(eax, ptr[p]);
			mov(rax, ptr[p]);
			mov(ptr[p], al);
			mov(ptr[p], ax);
			mov(ptr[p], eax);
			mov(ptr[p], rax);
			mov(eax, ptr[0x1234]); // ModRM(SIB) if disp fits in 32 bits
			// moffs64 is available only for al/ax/eax/rax
			CYBOZU_TEST_EXCEPTION(mov(ecx, ptr[p]), Error);
			CYBOZU_TEST_EXCEPTION(mov(ptr[p], rcx), Error);
#else
			mov(al, ptr[0x1234]);
			mov(ax, ptr[0x1234]);
			mov(eax, ptr[0x1234]);
			mov(ptr[0x1234], al);
			mov(ptr[0x1234], ax);
			mov(ptr[0x1234], eax);
			mov(ecx, ptr[0x1234]); // ModRM
			mov(ptr[0x1234], ecx); // ModRM
#endif
		}
	} c;
	const uint8_t tbl[] = {
#ifdef XBYAK64
		0xa0, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0x66, 0xa1, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0xa1, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0x48, 0xa1, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0xa2, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0x66, 0xa3, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0xa3, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0x48, 0xa3, 0x89, 0x67, 0x45, 0x23, 0x01, 0x00, 0x00, 0x00,
		0x8b, 0x04, 0x25, 0x34, 0x12, 0x00, 0x00,
#else
		0xa0, 0x34, 0x12, 0x00, 0x00,
		0x66, 0xa1, 0x34, 0x12, 0x00, 0x00,
		0xa1, 0x34, 0x12, 0x00, 0x00,
		0xa2, 0x34, 0x12, 0x00, 0x00,
		0x66, 0xa3, 0x34, 0x12, 0x00, 0x00,
		0xa3, 0x34, 0x12, 0x00, 0x00,
		0x8b, 0x0d, 0x34, 0x12, 0x00, 0x00,
		0x89, 0x0d, 0x34, 0x12, 0x00, 0x00,
#endif
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

// read little-endian n bytes
static size_t getSize_tAsLE(const uint8_t *p, size_t n)
{
	size_t v = 0;
	for (size_t i = 0; i < n; i++) v |= size_t(p[i]) << (i * 8);
	return v;
}

// mov eax|ax|al, [label] and mov [label], eax|ax|al (absolute address of label)
CYBOZU_TEST_AUTO(mov_moffs_label)
{
	struct Code : Xbyak::CodeGenerator {
		Label L1, L2;
		Code()
		{
			mov(eax, ptr[L1]); // forward ref
			mov(ptr[L2+4], al); // forward ref with disp
		L(L1);
			dd(0);
			mov(ax, ptr[L1]); // backward ref
		L(L2);
			dq(0);
#ifdef XBYAK64
			mov(ptr[L2], rax); // backward ref
#else
			mov(ptr[L2], eax); // backward ref
#endif
		}
	} c;
	const uint8_t *code = c.getCode();
	// size of moffs (misc32 may be built with -DXBYAK32 on a 64-bit host, so don't use sizeof(void*))
#ifdef XBYAK64
	const size_t A = 8;
	const size_t mask = size_t(-1);
#else
	const size_t A = 4;
	const size_t mask = 0xffffffff; // the low 32 bits of the address are encoded
#endif
	const size_t L1 = size_t(c.L1.getAddress());
	const size_t L2 = size_t(c.L2.getAddress());
	size_t pos = 0;
	CYBOZU_TEST_EQUAL(code[pos], 0xa1);
	CYBOZU_TEST_EQUAL(getSize_tAsLE(code + pos + 1, A), L1 & mask);
	pos += 1 + A;
	CYBOZU_TEST_EQUAL(code[pos], 0xa2);
	CYBOZU_TEST_EQUAL(getSize_tAsLE(code + pos + 1, A), (L2 + 4) & mask);
	pos += 1 + A;
	CYBOZU_TEST_EQUAL(size_t(code + pos), L1);
	pos += 4;
	CYBOZU_TEST_EQUAL(code[pos], 0x66);
	CYBOZU_TEST_EQUAL(code[pos + 1], 0xa1);
	CYBOZU_TEST_EQUAL(getSize_tAsLE(code + pos + 2, A), L1 & mask);
	pos += 2 + A;
	CYBOZU_TEST_EQUAL(size_t(code + pos), L2);
	pos += 8;
#ifdef XBYAK64
	CYBOZU_TEST_EQUAL(code[pos], 0x48);
	pos++;
#endif
	CYBOZU_TEST_EQUAL(code[pos], 0xa3);
	CYBOZU_TEST_EQUAL(getSize_tAsLE(code + pos + 1, A), L2 & mask);
	pos += 1 + A;
	CYBOZU_TEST_EQUAL(c.getSize(), pos);
}

CYBOZU_TEST_AUTO(scalar_xmm_only)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(vrsqrt14sd(ymm1, ymm2, ymm3), Error);
			CYBOZU_TEST_EXCEPTION(vrsqrt14ss(zmm1, zmm2, zmm3), Error);
			CYBOZU_TEST_NO_EXCEPTION(vrsqrt14sd(xmm1, xmm2, xmm3));
			CYBOZU_TEST_EXCEPTION(vcmpsd(k1, ymm2, ymm3, 1), Error);
			CYBOZU_TEST_EXCEPTION(vcmpss(k1, zmm2, ptr[eax], 1), Error);
			CYBOZU_TEST_NO_EXCEPTION(vcmpsd(k1, xmm2, xmm3, 1));
			CYBOZU_TEST_NO_EXCEPTION(vcmpps(k1, zmm2, zmm3, 1));
		}
	} code;
}

CYBOZU_TEST_AUTO(ifma)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			vpmadd52huq(xm0, xm1, xm2); // EVEX (AVX512-IFMA)
			vpmadd52huq(xm0, xm1, xm2, VexEncoding); // VEX (AVX-IFMA)
			setDefaultEncoding(VexEncoding);
			vpmadd52huq(xm0, xm1, xm2); // VEX
			vpmadd52huq(xm0, xm1, xm2, EvexEncoding); // EVEX
		}
	} c;
	const uint8_t tbl[] = {
		0x62, 0xF2, 0xF5, 0x08, 0xB5, 0xC2,
		0xC4, 0xE2, 0xF1, 0xB5, 0xC2,
		0xC4, 0xE2, 0xF1, 0xB5, 0xC2,
		0x62, 0xF2, 0xF5, 0x08, 0xB5, 0xC2,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

CYBOZU_TEST_AUTO(compOperand)
{
	using namespace Xbyak::util;
	CYBOZU_TEST_ASSERT(eax == eax);
	CYBOZU_TEST_ASSERT(ecx != xmm0);
	CYBOZU_TEST_ASSERT(ptr[eax] == ptr[eax]);
	CYBOZU_TEST_ASSERT(dword[eax] != ptr[eax]);
	CYBOZU_TEST_ASSERT(ptr[eax] != ptr[eax+3]);
}

CYBOZU_TEST_AUTO(mov_const)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			const struct {
				uint64_t v;
				int bit;
				bool error;
			} tbl[] = {
				{ uint64_t(-1), 8, false },
				{ 0x12, 8, false },
				{ 0x80, 8, false },
				{ 0xff, 8, false },
				{ 0x100, 8, true },

				{ 1, 16, false },
				{ uint64_t(-1), 16, false },
				{ 0x7fff, 16, false },
				{ 0xffff, 16, false },
				{ 0x10000, 16, true },

				{ uint64_t(-1), 32, false },
				{ 0x7fffffff, 32, false },
				{ uint64_t(-0x7fffffff), 32, false },
				{ 0xffffffff, 32, false },
				{ 0x100000000ull, 32, true },

#ifdef XBYAK64
				{ uint64_t(-1), 64, false },
				{ 0x7fffffff, 64, false },
				{ 0xffffffffffffffffull, 64, false },
				{ 0x80000000, 64, true },
				{ 0xffffffff, 64, true },
#endif
			};
			for (size_t i = 0; i < CYBOZU_NUM_OF_ARRAY(tbl); i++) {
				const int bit = tbl[i].bit;
				const uint64_t v = tbl[i].v;
				const Xbyak::AddressFrame& af = bit == 8 ? byte : bit == 16 ? word : bit == 32 ? dword : qword;
				if (tbl[i].error) {
					CYBOZU_TEST_EXCEPTION(mov(af[eax], v), Xbyak::Error);
				} else {
					CYBOZU_TEST_NO_EXCEPTION(mov(af[eax], v));
				}
			}
			CYBOZU_TEST_EXCEPTION(mov(cx, al), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(mov(al, cx), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(mov(eax, cx), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(mov(eax, byte[eax]), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(mov(word[eax], al), Xbyak::Error);
#ifdef XBYAK64
			CYBOZU_TEST_EXCEPTION(mov(word[rax], rax), Xbyak::Error);
			CYBOZU_TEST_NO_EXCEPTION(mov(rax, ptr[(void*)0x7fffffff]));
			for (int i = 4; i < 8; i++) {
				CYBOZU_TEST_EXCEPTION(add(ah, Reg8(i, true)), Xbyak::Error);
				CYBOZU_TEST_EXCEPTION(add(Reg8(i, true), dh), Xbyak::Error);
			}
			for (int i = 8; i < 32; i++) {
				CYBOZU_TEST_EXCEPTION(add(ah, Reg8(i)), Xbyak::Error);
				CYBOZU_TEST_EXCEPTION(add(Reg8(i), dh), Xbyak::Error);
			}
			CYBOZU_TEST_EXCEPTION(mov(ah, cx), Xbyak::Error);
			CYBOZU_TEST_EXCEPTION(mov(al, cx), Xbyak::Error);
#ifdef XBYAK_OLD_DISP_CHECK
			CYBOZU_TEST_NO_EXCEPTION(mov(rax, ptr[(void*)0x80000000]));
			CYBOZU_TEST_NO_EXCEPTION(mov(rax, ptr[(void*)0xffffffff]));
#endif
#endif
		}
	} code;
}

CYBOZU_TEST_AUTO(RegExp)
{
	using namespace Xbyak::util;
	Address defaultAddr; // default constructor
	(void)defaultAddr;
	int x = 0;
	eax + 0;
	0 + eax;
	eax + &x;
}

#ifdef XBYAK64
CYBOZU_TEST_AUTO(mov_8byte)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			mov(rax, ptr[(void*)0x17fffffff]);
			mov(rax, ptr[(void*)0x80000000ull]);
			mov(rax, ptr[(void*)0xffffffffull]);

			mov(rax, ptr[0x17fffffff]);
			mov(rax, ptr[0x80000000ull]);
			mov(rax, ptr[0xffffffffull]);
		}
	} c;
	const uint8_t tbl[] = {
		0x48, 0xa1, 0xff, 0xff, 0xff, 0x7f, 0x01, 0x00, 0x00, 0x00,
		0x48, 0xa1, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00,
		0x48, 0xa1, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,

		0x48, 0xa1, 0xff, 0xff, 0xff, 0x7f, 0x01, 0x00, 0x00, 0x00,
		0x48, 0xa1, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00,
		0x48, 0xa1, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}
#endif

CYBOZU_TEST_AUTO(const_addressing)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			mov(dword[0x7fffffff], edx);
		}
	} c;
	const uint8_t tbl[] = {
#ifdef XBYAK64
		0x89, 0x14, 0x25, 0xff, 0xff, 0xff, 0x7f
#else
		0x89, 0x15, 0xff, 0xff, 0xff, 0x7f
#endif
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

CYBOZU_TEST_AUTO(align)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			const size_t alignSize = 16;
			for (int padding = 0; padding < 20; padding++) {
				for (int i = 0; i < padding; i++) {
					db(1);
				}
				align(alignSize);
				CYBOZU_TEST_EQUAL(size_t(getCurr()) % alignSize, 0u);
			}
			align(alignSize);
			const uint8_t *p = getCurr();
			// do nothing if aligned
			align(alignSize);
			CYBOZU_TEST_EQUAL(p, getCurr());
		}
	} c;
}
CYBOZU_TEST_AUTO(kmask)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(kmovb(k1, ax), std::exception);
			CYBOZU_TEST_EXCEPTION(kmovw(k1, ax), std::exception);
			CYBOZU_TEST_EXCEPTION(kmovd(k1, ax), std::exception);
			CYBOZU_TEST_EXCEPTION(kmovq(k1, eax), std::exception);
#ifdef XBYAK64
			CYBOZU_TEST_EXCEPTION(kmovb(k1, rax), std::exception);
			CYBOZU_TEST_EXCEPTION(kmovw(k1, rax), std::exception);
			CYBOZU_TEST_EXCEPTION(kmovd(k1, rax), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(kmovq(k1, rax));
#endif
#if XBYAK_ALLOW_K0_MASK == 1
			CYBOZU_TEST_NO_EXCEPTION(vmovaps(xm0|k0, ptr[eax]));
#else
			CYBOZU_TEST_EXCEPTION(vmovaps(xm0|k0, ptr[eax]), std::exception);
#endif
			checkT_z();
		}
		// T_z is dropped when no mask register is specified because
		// EVEX.z=1 with EVEX.aaa=000 is an invalid encoding (#UD),
		// so the encoded bytes are the same as without T_z.
		void checkT_z()
		{
			const uint8_t *p1 = getCurr();
			vmovaps(zm0, ptr[eax]);
			vaddpd(zm1, zm1, zm1);
			vaddpd(zm1, zm1, zm1|T_rn_sae);
			vaddpd(zm1, zm1, zm1|T_rz_sae);
			vmpsadbw(xm1, xm4, ptr[eax+64], 5);
			vcvt2ph2bf8(xm1, xm2, ptr_b[eax+64]);
			vcvt2ph2bf8s(ym1, ym2, ptr_b[eax+64]);
			vcvt2ph2hf8(zm1, zm2, ptr_b[eax+64]);
			vcvt2ph2hf8s(xm1, xm2, ptr_b[eax+64]);
			const uint8_t *p2 = getCurr();
			vmovaps(zm0|T_z, ptr[eax]);
			vaddpd(zm1|T_z, zm1, zm1);
			vaddpd(zm1|T_z, zm1, zm1|T_rn_sae);
			vaddpd(zm1|T_z, zm1, zm1|T_rz_sae);
			vmpsadbw(xm1|T_z, xm4, ptr[eax+64], 5);
			vcvt2ph2bf8(xm1|T_z, xm2, ptr_b[eax+64]);
			vcvt2ph2bf8s(ym1|T_z, ym2, ptr_b[eax+64]);
			vcvt2ph2hf8(zm1|T_z, zm2, ptr_b[eax+64]);
			vcvt2ph2hf8s(xm1|T_z, xm2, ptr_b[eax+64]);
			const uint8_t *end = getCurr();
			CYBOZU_TEST_EQUAL(p2 - p1, end - p2);
			CYBOZU_TEST_EQUAL_ARRAY(p1, p2, end - p2);
		}
	} c;
}

// {z} (zeroing-masking) has no architectural meaning when the destination of a
// store-form instruction is memory; only merge-masking ({k} without {z}) is
// valid there.
CYBOZU_TEST_AUTO(store_zero)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// mode=false family (narrow dest is byte-sized relative to source)
			CYBOZU_TEST_NO_EXCEPTION(vpmovdb(ptr[eax], xmm3|k4));
			CYBOZU_TEST_EXCEPTION(vpmovdb(ptr[eax], xmm3|k4|T_z), std::exception);
			// mode=true family (narrow dest is word/dword-sized relative to source)
			CYBOZU_TEST_NO_EXCEPTION(vpmovqd(ptr[eax], xmm3|k4));
			CYBOZU_TEST_EXCEPTION(vpmovqd(ptr[eax], xmm3|k4|T_z), std::exception);
			// store forms dispatched via opVex with T_M_K
			CYBOZU_TEST_NO_EXCEPTION(vmovaps(ptr[eax], zmm3|k4));
			CYBOZU_TEST_EXCEPTION(vmovaps(ptr[eax], zmm3|k4|T_z), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovaps(ptr[eax]|k4|T_z, zmm3), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vmovdqu8(ptr[eax], zmm3|k4));
			CYBOZU_TEST_EXCEPTION(vmovdqu8(ptr[eax], zmm3|k4|T_z), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vcompressps(ptr[eax], zmm3|k4));
			CYBOZU_TEST_EXCEPTION(vcompressps(ptr[eax], zmm3|k4|T_z), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vpcompressd(ptr[eax], zmm3|k4));
			CYBOZU_TEST_EXCEPTION(vpcompressd(ptr[eax], zmm3|k4|T_z), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vextractf32x4(ptr[eax], zmm3|k4, 1));
			CYBOZU_TEST_EXCEPTION(vextractf32x4(ptr[eax], zmm3|k4|T_z, 1), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vcvtps2ph(ptr[eax], zmm3|k4, 0));
			CYBOZU_TEST_EXCEPTION(vcvtps2ph(ptr[eax], zmm3|k4|T_z, 0), std::exception);
			// register destination still accepts {z}
			CYBOZU_TEST_NO_EXCEPTION(vmovaps(zmm1|k4|T_z, ptr[eax]));
			CYBOZU_TEST_NO_EXCEPTION(vpmovdb(xmm1|k4|T_z, xmm3));
			CYBOZU_TEST_NO_EXCEPTION(vpcompressd(xmm1|k4|T_z, xmm3));
			CYBOZU_TEST_NO_EXCEPTION(vextractf32x4(xmm1|k4|T_z, zmm3, 1));
		}
	} c;
}

// an explicitly sized memory operand must match the size which the instruction accesses
CYBOZU_TEST_AUTO(insert_extract_mem_size)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// the code does not depend on whether the size is specified or not
			const uint8_t *p1 = getCurr();
			pinsrb(xmm1, ptr[eax], 1); pinsrw(xmm1, ptr[eax], 1); pinsrd(xmm1, ptr[eax], 1);
			pextrb(ptr[eax], xmm1, 1); pextrw(ptr[eax], xmm1, 1); pextrd(ptr[eax], xmm1, 1);
			extractps(ptr[eax], xmm1, 1);
			movd(xmm1, ptr[eax]); movd(ptr[eax], xmm1); movd(mm1, ptr[eax]);
			movq(xmm1, ptr[eax]); movq(ptr[eax], xmm1); movq(mm1, ptr[eax]);
			vpinsrb(xmm1, xmm2, ptr[eax], 1); vpinsrw(xmm1, xmm2, ptr[eax], 1); vpinsrd(xmm1, xmm2, ptr[eax], 1);
			vpextrb(ptr[eax], xmm1, 1); vpextrw(ptr[eax], xmm1, 1); vpextrd(ptr[eax], xmm1, 1);
			vextractps(ptr[eax], xmm1, 1);
			vmovd(xmm1, ptr[eax]); vmovd(ptr[eax], xmm1);
			vmovq(xmm1, ptr[eax]); vmovq(ptr[eax], xmm1);
			vmovw(xmm1, ptr[eax]); vmovw(ptr[eax], xmm1);
			const uint8_t *p2 = getCurr();
			pinsrb(xmm1, byte[eax], 1); pinsrw(xmm1, word[eax], 1); pinsrd(xmm1, dword[eax], 1);
			pextrb(byte[eax], xmm1, 1); pextrw(word[eax], xmm1, 1); pextrd(dword[eax], xmm1, 1);
			extractps(dword[eax], xmm1, 1);
			movd(xmm1, dword[eax]); movd(dword[eax], xmm1); movd(mm1, dword[eax]);
			movq(xmm1, qword[eax]); movq(qword[eax], xmm1); movq(mm1, qword[eax]);
			vpinsrb(xmm1, xmm2, byte[eax], 1); vpinsrw(xmm1, xmm2, word[eax], 1); vpinsrd(xmm1, xmm2, dword[eax], 1);
			vpextrb(byte[eax], xmm1, 1); vpextrw(word[eax], xmm1, 1); vpextrd(dword[eax], xmm1, 1);
			vextractps(dword[eax], xmm1, 1);
			vmovd(xmm1, dword[eax]); vmovd(dword[eax], xmm1);
			vmovq(xmm1, qword[eax]); vmovq(qword[eax], xmm1);
			vmovw(xmm1, word[eax]); vmovw(word[eax], xmm1);
			const uint8_t *end = getCurr();
			CYBOZU_TEST_EQUAL(p2 - p1, end - p2);
			CYBOZU_TEST_EQUAL_ARRAY(p1, p2, end - p2);
			// bad size
			CYBOZU_TEST_EXCEPTION(pinsrb(xmm1, dword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pinsrw(xmm1, dword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pinsrw(mm1, dword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pinsrd(xmm1, qword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pextrb(dword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pextrw(dword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pextrd(qword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(extractps(qword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(movd(xmm1, qword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(movd(qword[eax], xmm1), std::exception);
			CYBOZU_TEST_EXCEPTION(movd(mm1, qword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(movq(xmm1, dword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(movq(dword[eax], xmm1), std::exception);
			CYBOZU_TEST_EXCEPTION(movq(mm1, dword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vpinsrb(xmm1, xmm2, dword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpinsrw(xmm1, xmm2, dword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpinsrd(xmm1, xmm2, qword[eax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpextrb(dword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpextrw(dword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpextrd(qword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vextractps(qword[eax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovd(xmm1, qword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovd(qword[eax], xmm1), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovq(xmm1, dword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovq(dword[eax], xmm1), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovw(xmm1, dword[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vmovw(dword[eax], xmm1), std::exception);
#ifdef XBYAK64
			CYBOZU_TEST_NO_EXCEPTION(pinsrq(xmm1, qword[rax], 1));
			CYBOZU_TEST_NO_EXCEPTION(vpinsrq(xmm1, xmm2, qword[rax], 1));
			CYBOZU_TEST_NO_EXCEPTION(vpextrq(qword[rax], xmm1, 1));
			CYBOZU_TEST_EXCEPTION(pinsrq(xmm1, dword[rax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(pextrq(dword[rax], xmm1, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpinsrq(xmm1, xmm2, dword[rax], 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vpextrq(dword[rax], xmm1, 1), std::exception);
#endif
		}
	} c;
}

// {k}, {z}, {er}/{sae} and broadcast must not be ignored by non AVX-512 instructions
CYBOZU_TEST_AUTO(evex_modifier_on_legacy)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// SSE
			CYBOZU_TEST_NO_EXCEPTION(addps(xmm1, xmm2));
			CYBOZU_TEST_EXCEPTION(addps(xmm1|k5, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(addps(xmm1|k5|T_z, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(addps(xmm1|T_z, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(addps(xmm1, xmm2|k5), std::exception);
			CYBOZU_TEST_EXCEPTION(addps(xmm1, ptr_b[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(addps(xmm1|T_rn_sae, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(addps(xmm1, xmm2|T_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(paddd(xmm1|k1|T_z, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(movaps(xmm1|k1, ptr[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(movaps(ptr[eax]|k1, xmm1), std::exception);
			CYBOZU_TEST_EXCEPTION(cmpunordss(xmm1|k5, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(pshufd(xmm1|k1, xmm2, 3), std::exception);
			CYBOZU_TEST_EXCEPTION(movd(xmm1|k1, eax), std::exception);
			CYBOZU_TEST_EXCEPTION(cvtsi2sd(xmm1|k1, eax), std::exception);
			CYBOZU_TEST_EXCEPTION(paddb(mm1|k1, mm2), std::exception);
			// GPR
			CYBOZU_TEST_NO_EXCEPTION(add(ecx, edx));
			CYBOZU_TEST_EXCEPTION(add(ecx|k1, edx), std::exception);
			CYBOZU_TEST_EXCEPTION(add(ecx, edx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(add(ecx, ptr_b[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(add(ecx|k1, 3), std::exception);
			CYBOZU_TEST_EXCEPTION(mov(ecx|T_z, edx), std::exception);
			CYBOZU_TEST_EXCEPTION(mov(ecx|k1, 3), std::exception);
			CYBOZU_TEST_EXCEPTION(mov(ptr[eax]|k1, ecx), std::exception);
			CYBOZU_TEST_EXCEPTION(inc(ecx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(not_(ecx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(shl(ecx|k1, 3), std::exception);
			CYBOZU_TEST_EXCEPTION(bswap(ecx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(setz(cl|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(xchg(ecx|k1, eax), std::exception);
#ifdef XBYAK64
			CYBOZU_TEST_EXCEPTION(push(rcx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(pop(rcx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(jmp(rcx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(call(rcx|k1), std::exception);
			// APX
			CYBOZU_TEST_NO_EXCEPTION(add(rax|T_nf, r20, rdx));
			CYBOZU_TEST_EXCEPTION(add(r20|k1, rdx), std::exception);
			CYBOZU_TEST_EXCEPTION(add(rax|k1, r20, rdx), std::exception);
			CYBOZU_TEST_EXCEPTION(add(rax, r20, rdx|k2), std::exception);
			CYBOZU_TEST_EXCEPTION(add(rax|T_z, r20, rdx), std::exception);
			CYBOZU_TEST_EXCEPTION(add(rax|T_nf, rdx, ptr_b[rcx]), std::exception);
			CYBOZU_TEST_EXCEPTION(ccmpb(ptr_b[rax], edx), std::exception);
			CYBOZU_TEST_EXCEPTION(ccmpb(eax|k1, edx), std::exception);
			CYBOZU_TEST_EXCEPTION(ccmpb(eax|k1, 3), std::exception);
#else
			CYBOZU_TEST_EXCEPTION(push(ecx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(pop(ecx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(jmp(ecx|k1), std::exception);
			CYBOZU_TEST_EXCEPTION(call(ecx|k1), std::exception);
#endif
		}
	} c;
}

// the register form of r/m must have the size determined by the vector length
CYBOZU_TEST_AUTO(mixed_vector_size)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// full vector
			CYBOZU_TEST_NO_EXCEPTION(vaddps(zmm1, zmm2, zmm3));
			CYBOZU_TEST_NO_EXCEPTION(vaddps(zmm1, zmm2, zmm3|T_rn_sae));
			CYBOZU_TEST_EXCEPTION(vaddps(zmm1, zmm2, xmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vaddps(zmm1, zmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vaddps(ymm1, ymm2, xmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vaddps(xmm1, xmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vaddps(xmm1, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vpaddd(ymm1, ymm2, zmm3), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vexp2pd(zmm1, zmm2));
			CYBOZU_TEST_EXCEPTION(vexp2pd(zmm1, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vrcp28ps(zmm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vrsqrt28pd(zmm1, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vpermilps(ymm1, xmm2, 3), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vpslld(ymm1, ymm2, 3));
			CYBOZU_TEST_EXCEPTION(vpslld(ymm1, xmm2, 3), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vmovddup(zmm1, zmm2));
			CYBOZU_TEST_EXCEPTION(vmovddup(zmm1, xmm2), std::exception);
			// xmm regardless of the vector length
			CYBOZU_TEST_NO_EXCEPTION(vpslld(zmm1, zmm2, xmm3));
			CYBOZU_TEST_EXCEPTION(vpslld(zmm1, zmm2, zmm3), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vbroadcastss(zmm1, xmm2));
			CYBOZU_TEST_EXCEPTION(vbroadcastss(zmm1, ymm2), std::exception);
			// scalar
			CYBOZU_TEST_NO_EXCEPTION(vucomxss(xmm1, xmm2));
			CYBOZU_TEST_EXCEPTION(vucomxss(xmm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcomiss(xmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vaddsd(xmm1, xmm2, ymm3), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vcvttsd2sis(ecx, xmm2));
			CYBOZU_TEST_EXCEPTION(vcvttsd2sis(ecx, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtsd2si(ecx, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtss2usi(ecx, zmm2), std::exception);
			// half, quarter and eighth vector
			CYBOZU_TEST_NO_EXCEPTION(vpmovsxbw(xmm1, xmm2));
			CYBOZU_TEST_NO_EXCEPTION(vpmovsxbw(ymm1, xmm2));
			CYBOZU_TEST_NO_EXCEPTION(vpmovsxbw(zmm1, ymm2));
			CYBOZU_TEST_EXCEPTION(vpmovsxbw(ymm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vpmovsxbw(zmm1, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vpmovsxbw(zmm1, zmm2), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vpmovzxbd(zmm1, xmm2));
			CYBOZU_TEST_EXCEPTION(vpmovzxbd(zmm1, ymm2), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vpmovzxbq(zmm1, xmm2));
			CYBOZU_TEST_EXCEPTION(vpmovzxbq(ymm1, ymm2), std::exception);
			// compress/expand use a full vector though disp8N is the element size
			CYBOZU_TEST_NO_EXCEPTION(vcompresspd(zmm1|k1, zmm2));
			CYBOZU_TEST_NO_EXCEPTION(vpexpandb(ymm1|k1|T_z, ymm2));
			CYBOZU_TEST_EXCEPTION(vcompresspd(zmm1|k1, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcompresspd(xmm1|k1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vexpandps(zmm1|k1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vpexpandw(xmm1|k1, ymm2), std::exception);
		}
	} c;
}

// rounding/sae on the GPR side of vcvt*2si must not be ignored
CYBOZU_TEST_AUTO(cvt2si_rounding_on_gpr)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// the same code as rounding on the xmm side
			const uint8_t *p1 = getCurr();
			vcvtsd2si(ecx, xmm2|T_rd_sae);
			vcvtss2si(ecx, xmm2|T_ru_sae);
			vcvttsd2si(ecx, xmm2|T_sae);
			vcvttss2si(ecx, xmm2|T_sae);
			const uint8_t *p2 = getCurr();
			vcvtsd2si(ecx|T_rd_sae, xmm2);
			vcvtss2si(ecx|T_ru_sae, xmm2);
			vcvttsd2si(ecx|T_sae, xmm2);
			vcvttss2si(ecx|T_sae, xmm2);
			const uint8_t *end = getCurr();
			CYBOZU_TEST_EQUAL(p2 - p1, end - p2);
			CYBOZU_TEST_EQUAL_ARRAY(p1, p2, end - p2);
			// invalid modifiers
			CYBOZU_TEST_EXCEPTION(vcvtsd2si(ecx|T_sae, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvttsd2si(ecx|T_rd_sae, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtsd2si(ecx|T_rd_sae, ptr[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvttss2si(ecx|T_sae, ptr[eax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtsd2si(ecx|T_rd_sae, xmm2|T_ru_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtsd2si(ecx|k1, xmm2), std::exception);
		}
	} c;
}

// {z} is invalid when the destination is a mask register. only {k} is allowed there.
CYBOZU_TEST_AUTO(opmask_dst_zero)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_NO_EXCEPTION(vcmpps(k1|k2, zmm1, zmm2, 0));
			CYBOZU_TEST_EXCEPTION(vcmpps(k1|k2|T_z, zmm1, zmm2, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vcmpps(k1|k2|T_z, zmm1, ptr[eax], 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vcmpps(k1|k2, zmm1|T_z, zmm2, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vcmpeqps(k1|k2|T_z, zmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcmpsd(k1|k2|T_z, xmm1, xmm2, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vcmpph(k1|k2|T_z, zmm1, zmm2, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vcmpbf16(k1|k2|T_z, zmm1, zmm2, 0), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vpcmpeqd(k1|k2, zmm1, zmm2));
			CYBOZU_TEST_EXCEPTION(vpcmpeqd(k1|k2|T_z, zmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vpcmpub(k1|k2|T_z, xmm1, xmm2, 1), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vptestmd(k1|k2, zmm1, zmm2));
			CYBOZU_TEST_EXCEPTION(vptestmd(k1|k2|T_z, zmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vptestnmq(k1|k2|T_z, zmm1, zmm2), std::exception);
			CYBOZU_TEST_NO_EXCEPTION(vfpclassps(k1|k2, zmm1, 0));
			CYBOZU_TEST_EXCEPTION(vfpclassps(k1|k2|T_z, zmm1, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vfpclasssd(k1|k2|T_z, xmm1, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vpshufbitqmb(k1|k2|T_z, zmm1, zmm2), std::exception);
			// T_z without a mask is dropped as for the other instructions
			CYBOZU_TEST_NO_EXCEPTION(vcmpps(k1|T_z, zmm1, zmm2, 0));
		}
	} c;
}

CYBOZU_TEST_AUTO(gather)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_NO_EXCEPTION(vgatherdpd(xmm1, ptr[eax+xmm2], xmm3));
			CYBOZU_TEST_EXCEPTION(vgatherdpd(xmm1, ptr[eax+xmm1], xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vgatherdpd(xmm1, ptr[eax+xmm2], xmm1), std::exception);
			CYBOZU_TEST_EXCEPTION(vgatherdpd(xmm2, ptr[eax+xmm1], xmm1), std::exception);

			CYBOZU_TEST_NO_EXCEPTION(vgatherdpd(xmm1|k2, ptr[eax+xmm2]));
			CYBOZU_TEST_EXCEPTION(vgatherdpd(xmm1, ptr[eax+xmm2]), std::exception);
			CYBOZU_TEST_EXCEPTION(vgatherdpd(xmm1|k2, ptr[eax+xmm1]), std::exception);

			CYBOZU_TEST_NO_EXCEPTION(vpscatterdd(ptr[eax+xmm2]|k2, xmm1));
			CYBOZU_TEST_NO_EXCEPTION(vpscatterdd(ptr[eax+xmm2], xmm1|k2));
			CYBOZU_TEST_NO_EXCEPTION(vpscatterdd(ptr[eax+xmm2]|k3, xmm2));

			CYBOZU_TEST_EXCEPTION(vpscatterdd(ptr[eax+xmm2], xmm1), std::exception);
		}
	} c;
}

#ifdef XBYAK64
CYBOZU_TEST_AUTO(bf16)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// AVX_NE_CONVERT
			vcvtneps2bf16(xmm15, xmm2, VexEncoding);
			vcvtneps2bf16(xmm15, xword[rax], VexEncoding);
			vcvtneps2bf16(xmm15, ymm2, VexEncoding);
			vcvtneps2bf16(xmm15, yword[rax], VexEncoding);
		}
	} c;
	const uint8_t tbl[] = {
		0xc4, 0x62, 0x7a, 0x72, 0xfa,
		0xc4, 0x62, 0x7a, 0x72, 0x38,
		0xc4, 0x62, 0x7e, 0x72, 0xfa,
		0xc4, 0x62, 0x7e, 0x72, 0x38,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

CYBOZU_TEST_AUTO(util_tmm)
{
	const uint8_t b[] = {
		0xC4, 0xE2, 0x7B, 0x49, 0xD0,  // TILEZERO TMM2
	};
	const size_t n = sizeof(b) / sizeof(b[0]);

	Xbyak::CodeGenerator code;
	code.tilezero(Xbyak::util::tmm2);

	CYBOZU_TEST_EQUAL(code.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(code.getCode(), b, n);
}

CYBOZU_TEST_AUTO(segment)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			putSeg(es); mov(eax, ptr[eax]);
			putSeg(cs); mov(eax, ptr[eax]);
			putSeg(ss); mov(eax, ptr[eax]);
			putSeg(ds); mov(eax, ptr[eax]);
		}
	} c;
	const uint8_t tbl[] = {
		0x26, 0x67, 0x8B, 0x00, // es
		0x2E, 0x67, 0x8B, 0x00, // cs
		0x36, 0x67, 0x8B, 0x00, // ss
		0x3E, 0x67, 0x8B, 0x00, // ds
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

CYBOZU_TEST_AUTO(tileloadd)
{
	struct Code : Xbyak::CodeGenerator {
		void notSupported()
		{
			tileloadd(tmm1, ptr[r8]);
		}
		void notSupported2()
		{
			tileloadd(tmm1, ptr[r8*2]);
		}
	} c;
	// current version does not support this sibmem format
	CYBOZU_TEST_EXCEPTION(c.notSupported(), std::exception);
	CYBOZU_TEST_EXCEPTION(c.notSupported2(), std::exception);
}

CYBOZU_TEST_AUTO(vnni)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// default encoding is EVEX
			vpdpbusd(xm0, xm1, xm2);
			vpdpbusd(xm0, xm1, xm2, EvexEncoding); // EVEX
			vpdpbusd(xm0, xm1, xm2, VexEncoding); // VEX
			setDefaultEncoding(VexEncoding);
			vpdpbusd(xm0, xm1, xm2); // VEX
			setDefaultEncoding(EvexEncoding);
			vpdpbusd(xm0, xm1, xm2); // EVEX
		}
		void badVex()
		{
			vpdpbusd(xm0, xm1, xm31, VexEncoding);
		}
	} c;
	const uint8_t tbl[] = {
		0x62, 0xF2, 0x75, 0x08, 0x50, 0xC2,
		0x62, 0xF2, 0x75, 0x08, 0x50, 0xC2,
		0xC4, 0xE2, 0x71, 0x50, 0xC2,
		0xC4, 0xE2, 0x71, 0x50, 0xC2,
		0x62, 0xF2, 0x75, 0x08, 0x50, 0xC2,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);

	CYBOZU_TEST_EXCEPTION(c.badVex(), std::exception);
}
#endif

#ifdef XBYAK32
CYBOZU_TEST_AUTO(waitpkg)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			tpause(eax);
			tpause(ebx);
			umonitor(cx);
			umonitor(ecx);
			umwait(eax);
			umwait(ebx);
		}
	} c;
	const uint8_t tbl[] = {
		// tpause
		0x66, 0x0f, 0xae, 0xf0,
		0x66, 0x0f, 0xae, 0xf3,
		// umonitor
		0x67, 0xf3, 0x0f, 0xae, 0xf1,
		0xf3, 0x0f, 0xae, 0xf1,
		// umwait
		0xf2, 0x0f, 0xae, 0xf0,
		0xf2, 0x0f, 0xae, 0xf3,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}
#endif

#ifdef XBYAK32
CYBOZU_TEST_AUTO(misc)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			cldemote(ptr[eax+esi*4+0x12]);
			movdiri(ptr[edx+esi*2+4], eax);
			movdir64b(eax, ptr[edx]);
			xresldtrk();
			xsusldtrk();
		}
	} c;
	const uint8_t tbl[] = {
		0x0f, 0x1c, 0x44, 0xb0, 0x12, // cldemote
		0x0f, 0x38, 0xf9, 0x44, 0x72, 0x04, // movdiri
		0x66, 0x0f, 0x38, 0xf8, 0x02, // movdir64b
		0xf2, 0x0f, 0x01, 0xe9, // xresldtrk
		0xf2, 0x0f, 0x01, 0xe8, // xsusldtrk
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}
#endif

CYBOZU_TEST_AUTO(cpu)
{
	// https://github.com/herumi/xbyak/issues/148
	using namespace Xbyak::util;
	Cpu cpu;
	CYBOZU_TEST_EQUAL(cpu.has(Cpu::tINTEL) && cpu.has(Cpu::tAMD), cpu.has(Cpu::tINTEL | Cpu::tAMD));
}

CYBOZU_TEST_AUTO(minmax)
{
	using namespace Xbyak::util;
	CYBOZU_TEST_EQUAL((std::min)(3, 4), local::min_(3, 4));
	CYBOZU_TEST_EQUAL((std::max)(3, 4), local::max_(3, 4));
}

#ifdef XBYAK32
CYBOZU_TEST_AUTO(rao_int)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			aadd(ptr[eax], ecx);
			aand(ptr[eax], ecx);
			aor(ptr[eax], ecx);
			axor(ptr[eax], ecx);
		}
	} c;
	const uint8_t tbl[] = {
		// aadd
		0x0f, 0x38, 0xfc, 0x08,
		// aand
		0x66, 0x0f, 0x38, 0xfc, 0x08,
		// aor
		0xf2, 0x0f, 0x38, 0xfc, 0x08,
		// axor
		0xf3, 0x0f, 0x38, 0xfc, 0x08,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}
#endif

#ifdef XBYAK64
CYBOZU_TEST_AUTO(vmovd)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			setDefaultEncodingAVX10(PreAVX10v2Encoding);
			vmovd(eax, xm1); // always AVX10.1
			vmovd(xm1, eax); // always AVX10.1
			vmovd(xm3, xm1); // always AVX10.2
			// AVX-512 (AVX10.1)
			vmovd(ptr[rax+128], xm1);
			vmovd(xm1, ptr[rax+128]);
			vmovd(ptr[rax+128], xm30);
			vmovd(xm30, ptr[rax+128]);

			setDefaultEncodingAVX10(AVX10v2Encoding);
			vmovd(eax, xm1); // always AVX10.1
			vmovd(xm1, eax); // always AVX10.1
			vmovd(xm3, xm1); // always AVX10.2
			// AVX10.2
			vmovd(ptr[rax+128], xm1);
			vmovd(xm1, ptr[rax+128]);
			vmovd(ptr[rax+128], xm30);
			vmovd(xm30, ptr[rax+128]);
		}
	} c;
	const uint8_t tbl[] = {
		0xc5, 0xf9, 0x7e, 0xc8, // avx10.1
		0xc5, 0xf9, 0x6e, 0xc8, // avx10.1
		0x62, 0xf1, 0x7e, 0x08, 0x7e, 0xd9, // avx10.2
		0xc5, 0xf9, 0x7e, 0x88, 0x80, 0x00, 0x00, 0x00, // avx
		0xc5, 0xf9, 0x6e, 0x88, 0x80, 0x00, 0x00, 0x00, // avx
		0x62, 0x61, 0x7d, 0x08, 0x7e, 0x70, 0x20, // avx10.1
		0x62, 0x61, 0x7d, 0x08, 0x6e, 0x70, 0x20, // avx10.1

		0xc5, 0xf9, 0x7e, 0xc8, // avx10.1
		0xc5, 0xf9, 0x6e, 0xc8, // avx10.1
		0x62, 0xf1, 0x7e, 0x08, 0x7e, 0xd9, // avx10.2
		0x62, 0xf1, 0x7d, 0x08, 0xd6, 0x48, 0x20, // avx10.2
		0x62, 0xf1, 0x7e, 0x08, 0x7e, 0x48, 0x20, // avx10.2
		0x62, 0x61, 0x7d, 0x08, 0xd6, 0x70, 0x20, // avx10.2
		0x62, 0x61, 0x7e, 0x08, 0x7e, 0x70, 0x20, // avx10.2
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

CYBOZU_TEST_AUTO(vmovw)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			setDefaultEncodingAVX10(PreAVX10v2Encoding);
			vmovw(eax, xm1); // always avx10.1
			vmovw(xm1, eax); // always avx10.1
			vmovw(xm3, xm1); // always avx10.2
			// AVX10.1
			vmovw(ptr[rax+128], xm1);
			vmovw(xm1, ptr[rax+128]);
			vmovw(ptr[rax+128], xm30);
			vmovw(xm30, ptr[rax+128]);

			setDefaultEncodingAVX10(AVX10v2Encoding);
			vmovw(eax, xm1); // always avx10.1
			vmovw(xm1, eax); // always avx10.1
			vmovw(xm3, xm1); // always avx10.2
			// AVX10.2
			vmovw(ptr[rax+128], xm1);
			vmovw(xm1, ptr[rax+128]);
			vmovw(ptr[rax+128], xm30);
			vmovw(xm30, ptr[rax+128]);
		}
	} c;
	const uint8_t tbl[] = {
		0x62, 0xf5, 0x7d, 0x08, 0x7e, 0xc8,
		0x62, 0xf5, 0x7d, 0x08, 0x6e, 0xc8,
		0x62, 0xf5, 0x7e, 0x08, 0x6e, 0xd9,
		0x62, 0xf5, 0x7d, 0x08, 0x7e, 0x48, 0x40,
		0x62, 0xf5, 0x7d, 0x08, 0x6e, 0x48, 0x40,
		0x62, 0x65, 0x7d, 0x08, 0x7e, 0x70, 0x40,
		0x62, 0x65, 0x7d, 0x08, 0x6e, 0x70, 0x40,

		0x62, 0xf5, 0x7d, 0x08, 0x7e, 0xc8,
		0x62, 0xf5, 0x7d, 0x08, 0x6e, 0xc8,
		0x62, 0xf5, 0x7e, 0x08, 0x6e, 0xd9,
		0x62, 0xf5, 0x7e, 0x08, 0x7e, 0x48, 0x40,
		0x62, 0xf5, 0x7e, 0x08, 0x6e, 0x48, 0x40,
		0x62, 0x65, 0x7e, 0x08, 0x7e, 0x70, 0x40,
		0x62, 0x65, 0x7e, 0x08, 0x6e, 0x70, 0x40,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

// a plain EGPR operand selects REX2 (shorter than EVEX); NF and ND forms still select EVEX
CYBOZU_TEST_AUTO(egpr_rex2)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			neg(r16);
			neg(r16d);
			neg(r16w);
			neg(r16b);
			not_(r20);
			mul(r20);
			imul(r20);
			div(r20);
			idiv(r20);
			neg(qword [r20+r30*2+8]);
			not_(word [r16]);
			shl(r16, 3);
			shr(r16w, 1);
			sar(r16d, cl);
			rol(r20b, 2);
			rcl(r16, 1);
			ror(r16, cl);
			setz(r16b);
			seta(r31b);
			setb(byte [r20+r30*2+8]);
			neg(rax|T_nf);
			shl(rax|T_nf, 3);
			neg(rcx, rax);
			shl(rcx, rax, 3);
			setb(r31b|T_zu);
		}
	} c;
	const uint8_t tbl[] = {
		// neg r16
		0xd5, 0x18, 0xf7, 0xd8,
		// neg r16d
		0xd5, 0x10, 0xf7, 0xd8,
		// neg r16w
		0x66, 0xd5, 0x10, 0xf7, 0xd8,
		// neg r16b
		0xd5, 0x10, 0xf6, 0xd8,
		// not r20
		0xd5, 0x18, 0xf7, 0xd4,
		// mul r20
		0xd5, 0x18, 0xf7, 0xe4,
		// imul r20
		0xd5, 0x18, 0xf7, 0xec,
		// div r20
		0xd5, 0x18, 0xf7, 0xf4,
		// idiv r20
		0xd5, 0x18, 0xf7, 0xfc,
		// neg qword [r20+r30*2+8]
		0xd5, 0x3a, 0xf7, 0x5c, 0x74, 0x08,
		// not word [r16]
		0x66, 0xd5, 0x10, 0xf7, 0x10,
		// shl r16, 3
		0xd5, 0x18, 0xc1, 0xe0, 0x03,
		// shr r16w, 1
		0x66, 0xd5, 0x10, 0xd1, 0xe8,
		// sar r16d, cl
		0xd5, 0x10, 0xd3, 0xf8,
		// rol r20b, 2
		0xd5, 0x10, 0xc0, 0xc4, 0x02,
		// rcl r16, 1
		0xd5, 0x18, 0xd1, 0xd0,
		// ror r16, cl
		0xd5, 0x18, 0xd3, 0xc8,
		// setz r16b
		0xd5, 0x90, 0x94, 0xc0,
		// seta r31b
		0xd5, 0x91, 0x97, 0xc7,
		// setb byte [r20+r30*2+8]
		0xd5, 0xb2, 0x92, 0x44, 0x74, 0x08,
		// {nf} neg rax
		0x62, 0xf4, 0xfc, 0x0c, 0xf7, 0xd8,
		// {nf} shl rax, 3
		0x62, 0xf4, 0xfc, 0x0c, 0xc1, 0xe0, 0x03,
		// neg rcx, rax
		0x62, 0xf4, 0xf4, 0x18, 0xf7, 0xd8,
		// shl rcx, rax, 3
		0x62, 0xf4, 0xf4, 0x18, 0xc1, 0xe0, 0x03,
		// {zu} setb r31b
		0x62, 0xdc, 0x7f, 0x18, 0x42, 0xc7,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}

// a plain EGPR of a 2-operand instruction whose legacy form is in map 0 or 1 is encoded by REX2 (EVEX only for ND/NF/ZU)
// the bytes are checked by xed
CYBOZU_TEST_AUTO(egpr_rex2_2op)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			imul(r16, r17);
			imul(r16d, r17d);
			imul(r16w, r17w);
			imul(rax, ptr [r16+r17*2]);
			imul(r16, r17, 5);
			imul(r16d, r17d, 0x12345678);
			imul(r16w, r17w, 0x1234);
			imul(rax, ptr [r16], 5);
			lzcnt(r16, r17);
			lzcnt(r16d, r17d);
			lzcnt(r16w, r17w);
			lzcnt(rax, ptr [r16]);
			tzcnt(r16, r17);
			tzcnt(r16d, r17d);
			tzcnt(r16w, r17w);
			tzcnt(rax, ptr [r16]);
			shld(r16, rcx, 3);
			shld(r16, rcx, cl);
			shld(eax, r16d, 3);
			shld(ptr [r16], r17, 3);
			shrd(r16, rcx, 3);
			shrd(r16, rcx, cl);
			shrd(r16w, r17w, cl);
			shrd(ptr [r16], r17, cl);
			imul(r16|T_nf, r17);
			imul(r16|T_nf, r17, 5);
			imul(r16|T_zu, r17, 5);
			imul(rcx, r16, r17);
			lzcnt(r16|T_nf, r17);
			tzcnt(r16|T_nf, r17);
			shld(r16|T_nf, rcx, 3);
			shld(r18, r16, rcx, 3);
			shrd(r18, r16, rcx, cl);
			popcnt(r16, r17);
			popcnt(r16d, r17d);
			popcnt(r16w, r17w);
			popcnt(rax, ptr [r16]);
			popcnt(r16|T_nf, r17);
		}
	} c;
	const uint8_t tbl[] = {
		// imul(r16, r17)
		0xd5, 0xd8, 0xaf, 0xc1,
		// imul(r16d, r17d)
		0xd5, 0xd0, 0xaf, 0xc1,
		// imul(r16w, r17w)
		0x66, 0xd5, 0xd0, 0xaf, 0xc1,
		// imul(rax, ptr [r16+r17*2])
		0xd5, 0xb8, 0xaf, 0x04, 0x48,
		// imul(r16, r17, 5)
		0xd5, 0x58, 0x6b, 0xc1, 0x05,
		// imul(r16d, r17d, 0x12345678)
		0xd5, 0x50, 0x69, 0xc1, 0x78, 0x56, 0x34, 0x12,
		// imul(r16w, r17w, 0x1234)
		0x66, 0xd5, 0x50, 0x69, 0xc1, 0x34, 0x12,
		// imul(rax, ptr [r16], 5)
		0xd5, 0x18, 0x6b, 0x00, 0x05,
		// lzcnt(r16, r17)
		0xf3, 0xd5, 0xd8, 0xbd, 0xc1,
		// lzcnt(r16d, r17d)
		0xf3, 0xd5, 0xd0, 0xbd, 0xc1,
		// lzcnt(r16w, r17w)
		0x66, 0xf3, 0xd5, 0xd0, 0xbd, 0xc1,
		// lzcnt(rax, ptr [r16])
		0xf3, 0xd5, 0x98, 0xbd, 0x00,
		// tzcnt(r16, r17)
		0xf3, 0xd5, 0xd8, 0xbc, 0xc1,
		// tzcnt(r16d, r17d)
		0xf3, 0xd5, 0xd0, 0xbc, 0xc1,
		// tzcnt(r16w, r17w)
		0x66, 0xf3, 0xd5, 0xd0, 0xbc, 0xc1,
		// tzcnt(rax, ptr [r16])
		0xf3, 0xd5, 0x98, 0xbc, 0x00,
		// shld(r16, rcx, 3)
		0xd5, 0x98, 0xa4, 0xc8, 0x03,
		// shld(r16, rcx, cl)
		0xd5, 0x98, 0xa5, 0xc8,
		// shld(eax, r16d, 3)
		0xd5, 0xc0, 0xa4, 0xc0, 0x03,
		// shld(ptr [r16], r17, 3)
		0xd5, 0xd8, 0xa4, 0x08, 0x03,
		// shrd(r16, rcx, 3)
		0xd5, 0x98, 0xac, 0xc8, 0x03,
		// shrd(r16, rcx, cl)
		0xd5, 0x98, 0xad, 0xc8,
		// shrd(r16w, r17w, cl)
		0x66, 0xd5, 0xd0, 0xad, 0xc8,
		// shrd(ptr [r16], r17, cl)
		0xd5, 0xd8, 0xad, 0x08,
		// imul(r16|T_nf, r17)
		0x62, 0xec, 0xfc, 0x0c, 0xaf, 0xc1,
		// imul(r16|T_nf, r17, 5)
		0x62, 0xec, 0xfc, 0x0c, 0x6b, 0xc1, 0x05,
		// imul(r16|T_zu, r17, 5)
		0x62, 0xec, 0xfc, 0x18, 0x6b, 0xc1, 0x05,
		// imul(rcx, r16, r17)
		0x62, 0xec, 0xf4, 0x18, 0xaf, 0xc1,
		// lzcnt(r16|T_nf, r17)
		0x62, 0xec, 0xfc, 0x0c, 0xf5, 0xc1,
		// tzcnt(r16|T_nf, r17)
		0x62, 0xec, 0xfc, 0x0c, 0xf4, 0xc1,
		// shld(r16|T_nf, rcx, 3)
		0x62, 0xfc, 0xfc, 0x0c, 0x24, 0xc8, 0x03,
		// shld(r18, r16, rcx, 3)
		0x62, 0xfc, 0xec, 0x10, 0x24, 0xc8, 0x03,
		// shrd(r18, r16, rcx, cl)
		0x62, 0xfc, 0xec, 0x10, 0xad, 0xc8,
		// popcnt(r16, r17)
		0xf3, 0xd5, 0xd8, 0xb8, 0xc1,
		// popcnt(r16d, r17d)
		0xf3, 0xd5, 0xd0, 0xb8, 0xc1,
		// popcnt(r16w, r17w)
		0x66, 0xf3, 0xd5, 0xd0, 0xb8, 0xc1,
		// popcnt(rax, ptr [r16])
		0xf3, 0xd5, 0x98, 0xb8, 0x00,
		// popcnt(r16|T_nf, r17)
		0x62, 0xec, 0xfc, 0x0c, 0x88, 0xc1,
	};
	CYBOZU_TEST_EQUAL(c.getSize(), sizeof(tbl));
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, sizeof(tbl));
}

// T_zu is accepted only by imul(reg, op, imm) and setcc
CYBOZU_TEST_AUTO(invalid_zu)
{
	struct Code : Xbyak::CodeGenerator {
		void ok()
		{
			imul(rax|T_zu, rcx, 3);
			setb(al|T_zu);
		}
		void bad(int i)
		{
			switch (i) {
			case 0: shld(rax|T_zu, rcx, 3); break;
			case 1: shld(rax, rcx|T_zu, 3); break;
			case 2: shrd(rax|T_zu, rcx, cl); break;
			case 3: shld(rdx|T_zu, rax, rcx, 3); break;
			case 4: shld(rdx, rax|T_zu, rcx, 3); break;
			case 5: add(rdx|T_zu, rax, rcx); break;
			case 6: add(rdx, rax|T_zu, rcx); break;
			case 7: add(rdx, rax, rcx|T_zu); break;
			case 8: add(rax|T_zu, rcx); break;
			case 9: neg(rax|T_zu); break;
			case 10: shl(rax|T_zu, 1); break;
			case 11: lzcnt(rax|T_zu, rcx); break;
			case 12: lzcnt(rax, rcx|T_zu); break;
			case 13: imul(rax, rcx|T_zu); break;
			case 14: cmovb(rdx|T_zu, rax, rcx); break;
			case 15: adcx(rax, rcx|T_zu); break;
			case 16: add(r16|T_zu, r17, r18); break;
			}
		}
		static int badNum() { return 17; }
	} c;
	const uint8_t tbl[] = {
		0x62, 0xf4, 0xfc, 0x18, 0x6b, 0xc1, 0x03,
		0x62, 0xf4, 0x7f, 0x18, 0x42, 0xc0,
	};
	c.ok();
	CYBOZU_TEST_EQUAL(c.getSize(), sizeof(tbl));
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, sizeof(tbl));
	for (int i = 0; i < Code::badNum(); i++) {
		CYBOZU_TEST_EXCEPTION(c.bad(i), std::exception);
	}
	CYBOZU_TEST_EQUAL(c.getSize(), sizeof(tbl));
}

#endif

// mov vpmldsabflydq tests to data/misc.txt
CYBOZU_TEST_AUTO(vpmldsabflydq)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(vpmldsabflydq(xmm1|k1, xmm2, xmm3, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vpmldsabflydq(zmm1|k1|T_z, zmm2, zmm3, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vpmldsabflydq(zmm1, zmm2, ptr_b [eax], 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vpmldsabflydq(xmm1, xmm2, ymm3, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(vpmldsabflydq(zmm1, zmm2, zmm3|T_sae, 0), std::exception);
		}
	} c;
}

/*
	encodings which are different from NASM 3
	movsx eax, ax / movsx ax, al / movsxd rax, eax: NASM uses cwde / cbw / cdqe
	xchg reg, reg: NASM swaps reg and r/m of ModRM
	push word imm: NASM uses imm8 if possible
	pextrw/pextrb r64, crc32 r64, r/m8, mov r64, seg: NASM omits REX.W
	ptr[rip + disp]: NASM does not support the syntax
	The expected values are generated by yasm 1.3.0.
*/
CYBOZU_TEST_AUTO(not_nasm)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			movsx(eax, ax);
			movsx(ax, al);
			xchg(cl, bl);
			xchg(cl, al);
			xchg(al, bl);
			xchg(bh, ah);
			xchg(di, si);
			xchg(cx, di);
			xchg(ax, dx);
			xchg(dx, ax);
			xchg(ecx, ebp);
			xchg(esi, ebp);
			xchg(eax, ecx);
			xchg(ecx, eax);
			xchg(eax, eax);
			push(byte, 0x7f);
			push(byte, 0x80);
			push(byte, 0xff);
			push(byte, 0x100);
			push(byte, 0x12345);
			push(word, 0x7fff);
			push(word, 0x8000);
			push(word, 0xffff);
			push(word, 0x10000);
			push(word, 0x12345);
#ifdef XBYAK64
			movsxd(rax, eax);
			xchg(rbp, rcx);
			xchg(rsp, r9);
			xchg(r13, rcx);
			xchg(r10, r11);
			xchg(rax, r8);
			xchg(r8, rax);
			xchg(ecx, r10d);
			xchg(r14d, ebp);
			xchg(r10d, r13d);
			xchg(eax, r8d);
			xchg(di, r15w);
			xchg(r11w, cx);
			xchg(r15w, r14w);
			xchg(bl, r12b);
			xchg(r8b, cl);
			xchg(r13b, r11b);
			xchg(al, r10b);
			xchg(r8b, al);
			pextrw(rsp, xmm7, 4);
			pextrw(r9, xmm8, 0xda);
			pextrb(rdx, xmm5, 4);
			pextrb(r10, xmm12, 0xda);
			crc32(rax, dl);
			crc32(r9, r10b);
			crc32(rax, byte [rax+rdx]);
			crc32(r11, byte [r9]);
			mov(r9, es);
			mov(r9, cs);
			mov(r9, ss);
			mov(r9, ds);
			mov(r9, fs);
			mov(r9, gs);
			mov(rax, fs);
			mov(byte [rip - 10], 3);
			mov(word [rip - 10], 3);
			mov(dword [rip - 10], 3);
			mov(qword [rip - 10], 3);
			mov(ptr [rip - 10], al);
			mov(ptr [rip - 10], ax);
			mov(ptr [rip - 10], eax);
			mov(ptr [rip - 10], rax);
			jmp(ptr [rip + 0x12345678]);
			call(ptr [rip + 0x12345678]);
			call(ptr [rip - 23]);
			call(ptr [rip - 23 + 56]);
#endif
		}
	} c;
	const uint8_t tbl[] = {
		0x0F, 0xBF, 0xC0,
		0x66, 0x0F, 0xBE, 0xC0,
		0x86, 0xD9,
		0x86, 0xC1,
		0x86, 0xD8,
		0x86, 0xE7,
		0x66, 0x87, 0xF7,
		0x66, 0x87, 0xF9,
		0x66, 0x92,
		0x66, 0x92,
		0x87, 0xE9,
		0x87, 0xEE,
		0x91,
		0x91,
#ifdef XBYAK64
		0x87, 0xC0,
#else
		0x90,
#endif
		0x6A, 0x7F,
		0x6A, 0x80,
		0x6A, 0xFF,
		0x6A, 0x00,
		0x6A, 0x45,
		0x66, 0x68, 0xFF, 0x7F,
		0x66, 0x68, 0x00, 0x80,
		0x66, 0x68, 0xFF, 0xFF,
		0x66, 0x68, 0x00, 0x00,
		0x66, 0x68, 0x45, 0x23,
#ifdef XBYAK64
		0x48, 0x63, 0xC0,
		0x48, 0x87, 0xCD,
		0x4C, 0x87, 0xCC,
		0x49, 0x87, 0xCD,
		0x4D, 0x87, 0xDA,
		0x49, 0x90,
		0x49, 0x90,
		0x44, 0x87, 0xD1,
		0x41, 0x87, 0xEE,
		0x45, 0x87, 0xEA,
		0x41, 0x90,
		0x66, 0x44, 0x87, 0xFF,
		0x66, 0x41, 0x87, 0xCB,
		0x66, 0x45, 0x87, 0xF7,
		0x44, 0x86, 0xE3,
		0x41, 0x86, 0xC8,
		0x45, 0x86, 0xDD,
		0x44, 0x86, 0xD0,
		0x41, 0x86, 0xC0,
		0x66, 0x48, 0x0F, 0xC5, 0xE7, 0x04,
		0x66, 0x4D, 0x0F, 0xC5, 0xC8, 0xDA,
		0x66, 0x48, 0x0F, 0x3A, 0x14, 0xEA, 0x04,
		0x66, 0x4D, 0x0F, 0x3A, 0x14, 0xE2, 0xDA,
		0xF2, 0x48, 0x0F, 0x38, 0xF0, 0xC2,
		0xF2, 0x4D, 0x0F, 0x38, 0xF0, 0xCA,
		0xF2, 0x48, 0x0F, 0x38, 0xF0, 0x04, 0x10,
		0xF2, 0x4D, 0x0F, 0x38, 0xF0, 0x19,
		0x49, 0x8C, 0xC1,
		0x49, 0x8C, 0xC9,
		0x49, 0x8C, 0xD1,
		0x49, 0x8C, 0xD9,
		0x49, 0x8C, 0xE1,
		0x49, 0x8C, 0xE9,
		0x48, 0x8C, 0xE0,
		0xC6, 0x05, 0xF6, 0xFF, 0xFF, 0xFF, 0x03,
		0x66, 0xC7, 0x05, 0xF6, 0xFF, 0xFF, 0xFF, 0x03, 0x00,
		0xC7, 0x05, 0xF6, 0xFF, 0xFF, 0xFF, 0x03, 0x00, 0x00, 0x00,
		0x48, 0xC7, 0x05, 0xF6, 0xFF, 0xFF, 0xFF, 0x03, 0x00, 0x00, 0x00,
		0x88, 0x05, 0xF6, 0xFF, 0xFF, 0xFF,
		0x66, 0x89, 0x05, 0xF6, 0xFF, 0xFF, 0xFF,
		0x89, 0x05, 0xF6, 0xFF, 0xFF, 0xFF,
		0x48, 0x89, 0x05, 0xF6, 0xFF, 0xFF, 0xFF,
		0xFF, 0x25, 0x78, 0x56, 0x34, 0x12,
		0xFF, 0x15, 0x78, 0x56, 0x34, 0x12,
		0xFF, 0x15, 0xE9, 0xFF, 0xFF, 0xFF,
		0xFF, 0x15, 0x21, 0x00, 0x00, 0x00,
#endif
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}
