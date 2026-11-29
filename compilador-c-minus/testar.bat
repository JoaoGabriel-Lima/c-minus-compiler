@echo off
rem ok_*.cm devem ser aceitos; erro_*.cm devem ser rejeitados.
for %%f in (testes\ok_*.cm) do (cminus.exe %%f >nul 2>&1 && (echo PASSOU  %%f) || (echo FALHOU  %%f))
for %%f in (testes\erro_*.cm) do (cminus.exe %%f >nul 2>&1 && (echo FALHOU  %%f) || (echo PASSOU  %%f ^(rejeitado^)))
