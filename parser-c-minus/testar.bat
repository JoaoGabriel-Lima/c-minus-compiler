@echo off
rem Roda todos os exemplos de exemplos\entrada e informa se foram aceitos ou rejeitados.
rem Os arquivos .asm (codigo MIPS) dos programas validos sao gravados em exemplos\saida.
cd /d "%~dp0"
if not exist exemplos\saida mkdir exemplos\saida
for %%f in (exemplos\entrada\*.cm) do (
  bin\analisador.exe -o exemplos\saida\%%~nf.asm %%f >nul 2>&1
  if errorlevel 1 (echo REJEITADO  %%f) else (echo ACEITO     %%f  -^> exemplos\saida\%%~nf.asm)
)
