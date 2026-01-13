cl keyboard_hook.c User32.lib
REM This puts it in shell:startup
move /y keyboard_hook.exe "%appdata%\Microsoft\Windows\Start Menu\Programs\Startup"