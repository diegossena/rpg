@ECHO OFF
CLS 
SET package_name=editor
SET compiler_flags=-O2 -Wall
SET include_flags=-Iinclude -Isrc
SET linker_flags=-ld3d11 -lDwrite -ldxguid -lgdi32 -lwinmm
SET defines=-DPLAYER_HIDDEN
:: clear exe
if EXIST .\bin\%package_name%.exe DEL .\bin\%package_name%.exe
ECHO %package_name% compiling...
:: get start time
for /F "tokens=1-4 delims=:.," %%a in ("%time%") do (
  SET /A "start=((((%%a*60)+1%%b %% 100)*60+1%%c %% 100)*100+1%%d %% 100)*10"
)
:: compile
gcc %compiler_flags% ./src/main.editor.c -o ./bin/%package_name% %defines% %include_flags% %linker_flags%
IF %ERRORLEVEL% NEQ 0 (
  GOTO :EOF
)
:: get end time
for /F "tokens=1-4 delims=:.," %%a in ("%time%") do (
  set /A "end=((((%%a*60)+1%%b %% 100)*60+1%%c %% 100)*100+1%%d %% 100)*10"
)
SET /A elapsed=end-start
:: bin size
for %%A in ("bin\%package_name%.exe") do (
  SET "tamanho=%%~zA"
)
ECHO %package_name% { time: %elapsed%ms, size: %tamanho% bytes }
:: execute
bin\%package_name% %params%