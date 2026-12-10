@echo off
echo *** nasm(32bit) ***
call test_nm
echo *** nasm(64bit) ***
call test_nm 64

call test_avx_all
