@echo off
echo ** nasm-avx(32bit) ***
call test_avx
echo ** nasm-avx(64bit) ***
call test_avx 64
rem echo ** nasm-avx512(32bit) ***
rem call test_avx512
rem echo ** nasm-avx512(64bit) ***
rem call test_avx512 64
