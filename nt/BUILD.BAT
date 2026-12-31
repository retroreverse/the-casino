@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for SFACAS.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-DGCWINNT -w- -c -3 -Od -k- -K -d
for %%F in (SFACAS DATETIME ROTATE REPROMPT ERRMSG SHA PRODUCT SHOWFILE PROMPT RANDOM REGCHECK ANSIRSTR REGLABEL MSGUTIL SPR2) do (
    %BC5%\BIN\BCC32 %CFLAGS% -I..\src -oobj\%%F.OBJ ..\src\%%F.C
    if errorlevel 1 exit /b 1
)
copy /y %BC5%\LIB\CW32MTI.LIB obj\CW32MTI.LIB >nul
pushd obj
for %%M in (xxa xxv matherr matherrl libmain) do (
    %BC5%\BIN\TLIB CW32MTI.LIB *%%M >nul
    if errorlevel 1 (popd & exit /b 1)
)
popd
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -L%BC5%\LIB %BC5%\LIB\C0D32.OBJ obj\SFACAS.OBJ obj\xxa.OBJ obj\xxv.OBJ obj\matherr.OBJ obj\matherrl.OBJ obj\libmain.OBJ obj\DATETIME.OBJ obj\ROTATE.OBJ obj\REPROMPT.OBJ obj\ERRMSG.OBJ obj\SHA.OBJ obj\PRODUCT.OBJ obj\SHOWFILE.OBJ obj\PROMPT.OBJ obj\RANDOM.OBJ obj\REGCHECK.OBJ obj\ANSIRSTR.OBJ obj\REGLABEL.OBJ obj\MSGUTIL.OBJ obj\SPR2.OBJ,out\SFACAS.DLL,out\SFACAS.MAP,obj\CW32MTI.LIB %BC5%\LIB\IMPORT32.LIB %WGDEV%\LIB\wgserver.lib %WGDEV%\LIB\galgsbl.lib,src\SFACAS.DEF
if errorlevel 1 exit /b 1
if exist SFACAS.MSG %WGDEV%\BIN\WGSMSX.EXE SFACAS.MSG
echo Built out\SFACAS.DLL
