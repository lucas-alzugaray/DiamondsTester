# GameTemplate

Plantilla base para la creación de proyectos de juegos (C++) en Visual Studio.

Este repositorio está diseñado para acelerar la creación de nuevos proyectos, configurando automáticamente:
- Nombre del proyecto
- Archivos principales
- Estructura base
  
## ¿Cómo usar esta plantilla?

### 1. Crear un repositorio desde la plantilla:   
  Ir a este repositorio: ```GameTemplate```.
  Click en "Use this template".
  Crear un nuevo repositorio (ej: MiNuevoJuego).

### 2. Clonar el proyecto en Visual Studio
En Visual Studio:
Abrir Visual Studio.
Ir a:
Archivo → Clonar repositorio.
Pegar la URL del repo que acabás de crear
(ej: https://github.com/tu-usuario/MiNuevoJuego).
Elegir la carpeta local.
Click en Clonar.

### 3. Resolver configuración inicial
Al abrir el proyecto, puede aparecer un mensaje tipo:
MSVC v143 (o similar) no encontrado.
En ese caso:
  Click en "Omitir y aplicar".

## En cuanto a la comunicación con el Proto:
Si el juego lleva comunicación con el proto en tiempo de ejecución, está implementado un pipeline que compila el juego en linux y lo sube automáticamente al dashboard. Para que el pipeline funcione es necesario setear las credenciales del desarrollador como secrets del repo, en el archivo ```my.secrets.example``` están defindos los nombres que debe tener cada secret. El juego debe estar creado en el dashboard y el nombre del juego debe estar seteado como variable del repo, en el archivo ```my.variables.example``` está definido el nombre que debe tener la variable. En el caso de no estar seteado se usa el nombre del repo para el pipeline.

## Notas:
- El proceso de inicialización ocurre automáticamente en el primer push
- Al inicializar, todo el texto que coincide con 'GameTemplate' es reemplazado por el nombre del repositorio (incluye archivos, clases, carpetas, etc.)
- Por lo que se recomienda usar nombres de repositorio sin espacios ni caracteres especiales
- No es necesario ejecutar scripts manuales
