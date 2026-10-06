@echo off
for %%D in (src include) do call :body "%%D"
goto :eof
:body
for /r "%~1" %%F in (*.h *.c *.cp *.cpp) do clang-format -i "%%F"
