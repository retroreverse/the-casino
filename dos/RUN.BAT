@echo off
b:\bin\bcc @PAD.CFG PAD.C > PAD.LOG
b:\bin\bcc @L2.CFG L2.C > L2.LOG
b:\bin\bcc @L2.CFG D5.C > D5.LOG
b:\bin\bcc @L3.CFG L3.C > L3.LOG
b:\bin\bcc @L3.CFG D7.C > D7.LOG
b:\bin\bcc @L4.CFG L4.C > L4.LOG
b:\bin\bcc @L4.CFG D8.C > D8.LOG
b:\bin\implib GALIMP.LIB MAJORBBS.DEF > GALIMP.LOG
b:\bin\implib GSBLIMP.LIB GALGSBL.DEF > GSBLIMP.LOG
if exist LOGLIB.LIB del LOGLIB.LIB
b:\bin\tlib LOGLIB.LIB +L3 +D7 +L4 +D8 > TLIB.LOG
b:\bin\tlink @BUILD.LNK > LINK.LOG
if errorlevel 1 goto failed
echo 0 > LINK.RC
goto done
:failed
echo 1 > LINK.RC
:done
exit
