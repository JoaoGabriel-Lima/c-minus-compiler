@echo off
rem Compila o parser-c-minus com ferramentas portateis (sem instalar nada).
rem O PATH so e alterado dentro desta execucao; o Windows nao e modificado.
setlocal
cd /d "%~dp0"

rem >>> Ajuste se voce extraiu as ferramentas em outra pasta:
set FERRAMENTAS=C:\ferramentas
set PATH=%FERRAMENTAS%\mingw64\bin;%FERRAMENTAS%\winflexbison;%PATH%

where gcc >nul 2>&1 || (echo [ERRO] gcc nao encontrado em %FERRAMENTAS%\mingw64\bin & exit /b 1)
where win_bison >nul 2>&1 || (echo [ERRO] win_bison nao encontrado em %FERRAMENTAS%\winflexbison & exit /b 1)
where win_flex >nul 2>&1 || (echo [ERRO] win_flex nao encontrado em %FERRAMENTAS%\winflexbison & exit /b 1)

if not exist build mkdir build
if not exist bin mkdir bin

echo [1/3] Bison...
win_bison -d -o build\parser.tab.c src\parser.y || goto erro
echo [2/3] Flex...
win_flex -o build\lex.yy.c src\scanner.l || goto erro
echo [3/3] GCC...
gcc -std=c11 -Wall -Wextra -Wpedantic -Wno-sign-compare -O2 -Isrc -Ibuild build\parser.tab.c build\lex.yy.c src\main.c src\arvore.c src\erros.c src\simbolos.c src\semantico.c src\gerador.c -o bin\analisador.exe || goto erro

echo.
echo Pronto: bin\analisador.exe criado. Exemplo:  bin\analisador.exe exemplos\entrada\EX4_IN_vetores-escopos.cm
exit /b 0

:erro
echo.
echo [FALHOU] veja a mensagem acima.
exit /b 1
