# HelloWorld Payload Samples

Tres binarios independientes diseñados para pruebas de mecanismos de persistencia en Windows.  
Cada uno demuestra la ejecución escribiendo un archivo de registro en `%TEMP%` y, si es posible, mostrando un cuadro de mensaje "Hello World" en la sesión activa de consola usando las APIs `WTSGetActiveConsoleSessionId` y `WTSSendMessageA`.

## 📦 Archivos

| Binario             | Tipo                 | Descripción |
|---------------------|----------------------|-------------|
| `HelloWorld.exe`    | Ejecutable de usuario | Proceso standalone que se ejecuta directamente. |
| `HelloWorldDll.dll` | Biblioteca dinámica  | DLL que registra su carga (`DLL_PROCESS_ATTACH`) y exporta la función `HelloWorld`. |
| `HelloWorldSrvc.exe`| Ejecutable de servicio | Implementa el modelo de servicio de Windows (SCM). También puede ejecutarse manualmente. |

## 📝 Registro de ejecución

Cada binario genera su propio archivo de log en el directorio temporal (`%TEMP%`):

| Binario             | Archivo de log        |
|---------------------|-----------------------|
| `HelloWorld.exe`    | `HelloWorldExe.log`   |
| `HelloWorldDll.dll` | `HelloWorldDll.log`   |
| `HelloWorldSrvc.exe`| `HelloWorldSrvc.log`  |

### Ubicación de los logs

Dependiendo del contexto de ejecución:

- **Usuario interactivo (incluye administrador elevado):**  
  `C:\Users\<Usuario>\AppData\Local\Temp\`
- **Cuenta SYSTEM (servicios, tareas programadas):**  
  `C:\Windows\Temp\`  
  (también puede aparecer en `C:\Windows\System32\config\systemprofile\AppData\Local\Temp\`)
- **Otro usuario (por suplantación):**  
  La carpeta `%TEMP%` correspondiente a dicho usuario.

Los logs contienen una línea con marca de tiempo, ruta del binario, PID y (para la DLL) el módulo que la cargó.

### Ejemplo de salida

**HelloWorldExe.log**