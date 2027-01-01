@echo off
:loop
gen.exe
b_s.exe
b.exe
fc t.out t.ans
if not errorlevel 1 goto loop