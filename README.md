# Terminal en C

## Uso
```cmd
run_terminal.bat
```
O manualmente:
```cmd
gcc -o terminal.exe terminal.c
terminal.exe
```
O con make:
```cmd
make run
```

## Características
- Terminal con colores y prompt personalizado
- Ejecuta comandos de Windows
- Comandos internos: `cd`, `exit`, `help`, `clear`, `pwd`
- Manejo de errores

## Comandos disponibles
- `help` - Mostrar ayuda
- `clear` - Limpiar pantalla
- `cd <directorio>` - Cambiar directorio
- `pwd` - Mostrar directorio actual
- `dir`, `type`, `echo`, etc. - Comandos Windows
- `exit` - Salir