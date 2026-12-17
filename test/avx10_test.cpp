#include <stdio.h>
#include <string.h>
#include <string>
#include <xbyak/xbyak.h>
#include <xbyak/xbyak_util.h>
#include <cybozu/inttype.hpp>
#include <cybozu/test.hpp>
#include <algorithm>

using namespace Xbyak;

// ymm with sae is not supported from avx10.2 rev 4.0.
CYBOZU_TEST_AUTO(ymm_with_sae)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(vaddpd(ymm1, ymm2, ymm3 |T_rn_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtph2ibs(xmm1, xmm31 | T_rd_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtph2ibs(ymm1, ymm31 | T_rd_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2ps2phx(ymm1, ymm2, ymm3 | T_rd_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vminmaxpd(ymm1, ymm2, ymm3 | T_sae, 1), std::exception);
			CYBOZU_TEST_EXCEPTION(vminmaxph(ymm1, ymm2, ymm3 | T_sae, 2), std::exception);
			CYBOZU_TEST_EXCEPTION(vminmaxps(ymm1, ymm2, ymm3 | T_sae, 3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtps2ibs(ym1, ym2|T_rd_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtps2ibs(xm1, xm2|T_rd_sae), std::exception);
		}
	} c;
}

// AVX10_CVT_BF16 converts have no {er}/{sae} form, and each operand size is tied to the destination
CYBOZU_TEST_AUTO(avx10_cvt_bf16_bad_operands)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// single source narrow: (xmm, xmm|ymm) or (ymm, zmm)
			CYBOZU_TEST_NO_EXCEPTION(vcvtbf162bf8(xmm1, ymm2));
			CYBOZU_TEST_EXCEPTION(vcvtbf162bf8(xmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf162bf8(ymm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf162hf8s(zmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf162uf8(xmm1, xmm2|T_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf162uf8s(ymm1, zmm2|T_rn_sae), std::exception);
			// two source narrow: all operands have the same size
			CYBOZU_TEST_EXCEPTION(vcvt2bf162bf8(xmm1, ymm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2bf162hf8(zmm1, zmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2bf162uf8(zmm1, zmm2, zmm3|T_rn_sae), std::exception);
			// biased: (xmm, xmm, xmm), (xmm, ymm, ymm), (ymm, zmm, zmm)
			CYBOZU_TEST_EXCEPTION(vcvtbiasbf162bf8(xmm1, xmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbiasbf162hf8(zmm1, zmm2, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbiasbf162hf8s(ymm1, zmm2, zmm3|T_sae), std::exception);
			// widen: (xmm, xmm), (ymm, xmm), (zmm, ymm); no broadcast
			CYBOZU_TEST_EXCEPTION(vcvtbf82bf16(xmm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvthf82bf16(zmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvthf82bf16(zmm1, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf82bf16(xmm1, ptr_b[rax]), std::exception);
		}
	} c;
}

CYBOZU_TEST_AUTO(avx10_int4_fp4_bad_operands)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			// single source: (xmm, xmm|ymm|zmm)
			CYBOZU_TEST_NO_EXCEPTION(vcvtph2bf4s(xmm1, zmm2));
			CYBOZU_TEST_EXCEPTION(vcvtph2sns(ymm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf162uns(zmm1, zmm2), std::exception);
			// two source: (xmm, xmm, xmm), (xmm, ymm, ymm), (ymm, zmm, zmm)
			CYBOZU_TEST_NO_EXCEPTION(vcvt2ph2bf4s(ymm1, zmm2, zmm3));
			CYBOZU_TEST_EXCEPTION(vcvt2ph2uns(xmm1, xmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2bf162sns(zmm1, zmm2, zmm3), std::exception);
			// biased: (xmm, xmm, xmm), (xmm, ymm, ymm), (xmm, zmm, zmm)
			CYBOZU_TEST_NO_EXCEPTION(vcvtbiasph2bf4s(xmm1, zmm2, zmm3));
			CYBOZU_TEST_EXCEPTION(vcvtbiasbf162bf4s(ymm1, ymm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbiasph2bf4s(xmm1, xmm2, ymm3), std::exception);
			// write-masking is not supported
			CYBOZU_TEST_EXCEPTION(vcvtph2bf4s(xmm1|k1, xmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbf162sns(xmm1|k1|T_z, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2ph2uns(xmm1|k1, xmm2, xmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2bf162bf4s(ymm1|k1, zmm2, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvtbiasph2bf4s(xmm1|k1, xmm2, xmm3), std::exception);
			// no embedded rounding or SAE
			CYBOZU_TEST_EXCEPTION(vcvtph2uns(xmm1, zmm2|T_rn_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(vcvt2ph2sns(ymm1, zmm2, zmm3|T_sae), std::exception);
		}
	} c;
}

CYBOZU_TEST_AUTO(avx10_vpinterleave_bad_operands)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_NO_EXCEPTION(vpinterleavelb(zmm1|k1|T_z, zmm2, ptr[rax]));
			CYBOZU_TEST_EXCEPTION(vpinterleavehb(xmm1, xmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vpinterleavelw(ymm1, xmm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vpinterleavehw(zmm1, zmm2, ptr_b[rax]), std::exception); // no broadcast
			CYBOZU_TEST_EXCEPTION(vpinterleavelb(zmm1, zmm2, zmm3|T_sae), std::exception);
		}
	} c;
}

CYBOZU_TEST_AUTO(avx10_bmm_bad_operands)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_NO_EXCEPTION(vbmacxor16x16x16(zmm1, zmm2, ptr[rax]));
			CYBOZU_TEST_EXCEPTION(vbmacxor16x16x16(ymm1, ymm2, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vbmacor16x16x16(zmm1, zmm2, ymm3), std::exception);
			// no write-masking, no broadcast
			CYBOZU_TEST_EXCEPTION(vbmacxor16x16x16(ymm1|k1, ymm2, ymm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vbmacor16x16x16(zmm1|k1|T_z, zmm2, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(vbmacor16x16x16(zmm1, zmm2, ptr_b[rax]), std::exception);
			// vbitrev takes a mask but no broadcast or SAE
			CYBOZU_TEST_NO_EXCEPTION(vbitrev(zmm1|k1|T_z, zmm2));
			CYBOZU_TEST_EXCEPTION(vbitrev(xmm1, ymm2), std::exception);
			CYBOZU_TEST_EXCEPTION(vbitrev(zmm1, ptr_b[rax]), std::exception);
			CYBOZU_TEST_EXCEPTION(vbitrev(zmm1, zmm2|T_sae), std::exception);
		}
	} c;
}

CYBOZU_TEST_AUTO(vmpsadbw)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			setDefaultEncodingAVX10();
			vmpsadbw(xm1, xm3, xm15, 3); // vex(avx)
			vmpsadbw(ym1, ym3, ptr[rax+128], 3); // vex(avx2)
			setDefaultEncodingAVX10(AVX10v2Encoding);
			vmpsadbw(ym1, ym3, ym15, 3); // evex(avx10.2)
			vmpsadbw(ym1, ym3, ptr[rax+128], 3); // evex(avx10.2)
			CYBOZU_TEST_EXCEPTION(vmpsadbw(ym1, ym3, ptr_b[rax+128], 3), Xbyak::Error); // broadcast is not supported
		}
	} c;
	const uint8_t tbl[] = {
		0xc4, 0xc3, 0x61, 0x42, 0xcf, 0x03,
		0xc4, 0xe3, 0x65, 0x42, 0x88, 0x80, 0x00, 0x00, 0x00, 0x03,
		0x62, 0xd3, 0x66, 0x28, 0x42, 0xcf, 0x03,
		0x62, 0xf3, 0x66, 0x28, 0x42, 0x48, 0x04, 0x03,
	};
	const size_t n = sizeof(tbl) / sizeof(tbl[0]);
	CYBOZU_TEST_EQUAL(c.getSize(), n);
	CYBOZU_TEST_EQUAL_ARRAY(c.getCode(), tbl, n);
}
