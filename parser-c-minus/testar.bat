@echo off
rem Roda todos os exemplos de exemplos\entrada e informa se foram aceitos ou rejeitados.
rem Para cada EXn_IN_nome.cm grava exemplos\saida\EXn_OUT_nome.txt (saida do compilador)
rem e, se o programa for valido, exemplos\saida\EXn_MIPS_nome.txt (codigo MIPS para o MARS).
setlocal enabledelayedexpansion
cd /d "%~dp0"
if not exist exemplos\saida mkdir exemplos\saida
for %%f in (exemplos\entrada\*.cm) do (
  set nome=%%~nf
  set saida=exemplos\saida\!nome:_IN_=_OUT_!.txt
  set mips=exemplos\saida\!nome:_IN_=_MIPS_!.txt
  bin\analisador.exe -o !mips! %%f > !saida! 2>&1
  if errorlevel 1 (echo INVALIDO  %%f) else (echo VALIDO    %%f  -^> !mips!)
)
