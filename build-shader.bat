@ECHO OFF
:: config
SET name=shader
:: shader compiler
ECHO Compiling shaders...
bin\fxc.exe /nologo /T vs_5_0 /E vs_main /Fo share/vs.cso etc/shader.hlsl
bin\fxc.exe /nologo /T ps_5_0 /E ps_main /Fo share/ps.cso etc/shader.hlsl
IF %ERRORLEVEL% NEQ 0 ECHO Error: %ERRORLEVEL% && EXIT /B %ERRORLEVEL%