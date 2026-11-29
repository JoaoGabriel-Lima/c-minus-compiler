@echo off
rem Compila o compilador C- usando ferramentas portateis (sem instalar nada).
rem O PATH so e alterado dentro desta execucao; o Windows nao e modificado.
setlocal

rem >>> Ajuste esta linha se voce extraiu as ferramentas em outra pasta:
set FERRAMENTAS=C:\ferramentas

set PATH=%FERRAMENTAS%\mingw64\bin;%FERRAMENTAS%\winflexbison;%PATH%

where gcc >nul 2>&1 || (echo [ERRO] gcc nao encontrado em %FERRAMENTAS%\mingw64\bin & exit /b 1)
where win_bison >nul 2>&1 || (echo [ERRO] win_bison nao encontrado em %FERRAMENTAS%\winflexbison & exit /b 1)
where win_flex >nul 2>&1 || (echo [ERRO] win_flex nao encontrado em %FERRAMENTAS%\winflexbison & exit /b 1)

echo [1/3] Bison...
win_bison -d parser.y || goto erro
echo [2/3] Flex...
win_flex scanner.l || goto erro
echo [3/3] GCC...
gcc -Wall -Wextra -g -o cminus.exe parser.tab.c lex.yy.c arvore.c erros.c simbolos.c semantico.c main.c || goto erro

echo.
echo Pronto: cminus.exe criado. Exemplo:  cminus.exe testes\ok_fatorial.cm
exit /b 0

:erro
echo.
echo [FALHOU] veja a mensagem acima.
exit /b 1
