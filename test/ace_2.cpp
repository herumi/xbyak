#include <stdio.h>
#include <string.h>
#include <xbyak/xbyak.h>
#include <cybozu/test.hpp>

#ifndef XBYAK64
	#error "only 64-bit mode"
#endif

using namespace Xbyak;

// This file has only negative tests for operand-guard exceptions.
// The regular encoding tests are in dataset/ace_2.txt.

// ACE v2 outer products (TOP2PHPS, TOP4MXB*, TOP8FMX*) have no {er}/{sae} form.
CYBOZU_TEST_AUTO(ace_2_bad_rounding)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(top2phps(tmm1, zmm2|T_rn_sae, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(top2phps(tmm1, zmm2, zmm3|T_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(top4mxbsups(tmm1, zmm2|T_rd_sae, zmm3, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top4mxbusps(tmm1, zmm2, zmm3|T_ru_sae, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top4mxbuups(tmm1, zmm2, zmm3|T_rz_sae, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top8fmxbf4ps(tmm1, zmm2|T_sae, zmm3, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top8fmxnssps(tmm1, zmm2, zmm3|T_rn_sae, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top8fmxnsups(tmm1, zmm2|T_rd_sae, zmm3, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top8fmxnusps(tmm1, zmm2, zmm3|T_ru_sae, 0), std::exception);
			CYBOZU_TEST_EXCEPTION(top8fmxnuups(tmm1, zmm2, zmm3|T_rz_sae, 0), std::exception);
		}
	} c;
}

// TOP1PS and TOP1PD take {er} but not {sae}.
CYBOZU_TEST_AUTO(ace_2_bad_sae)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(top1ps(tmm1, zmm2|T_sae, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(top1ps(tmm1, zmm2, zmm3|T_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(top1pd(tmm1, zmm2|T_sae, zmm3), std::exception);
			CYBOZU_TEST_EXCEPTION(top1pd(tmm1, zmm2, zmm3|T_sae), std::exception);
		}
	} c;
}

// TOP1PD takes an even-aligned zmm pair as the A-source.
CYBOZU_TEST_AUTO(ace_2_top1pd_odd_base)
{
	struct Code : Xbyak::CodeGenerator {
		Code()
		{
			CYBOZU_TEST_EXCEPTION(top1pd(tmm1, zmm1, zmm2), std::exception);
			CYBOZU_TEST_EXCEPTION(top1pd(tmm1, zmm3, zmm2|T_rn_sae), std::exception);
			CYBOZU_TEST_EXCEPTION(top1pd(tmm1, zmm31, zmm2), std::exception);
		}
	} c;
}
