# Proyecto final de Estructuras de Datos

## Sistema de gestión de contenedores mediante un árbol binario de búsqueda

Aplicación desarrollada en lenguaje C para registrar y administrar contenedores de una terminal marítima de Buenaventura usando un árbol binario de búsqueda (ABB). El identificador es un número aleatorio único entre 1 y 100.

## Archivos del proyecto

- `main.c`: menú, lectura y validación de datos e interacción con el usuario.
- `arbol.h`: estructuras y declaraciones de las funciones del ABB.
- `arbol.c`: operaciones del árbol, recorridos recursivos y liberación de memoria.
- `evidencias/`: carpeta para guardar las capturas reales de compilación y pruebas.

## Requisitos

- Compilador GCC.
- Terminal o consola (CMD, PowerShell, Linux o macOS).

## Compilación

Desde la carpeta raíz del proyecto, ejecutar:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c arbol.c -o contenedores
```

Si el comando termina sin mostrar errores, la compilación fue exitosa.

## Ejecución

En Windows:

```powershell
.\contenedores.exe
```

En Linux o macOS:

```bash
./contenedores
```

## Funcionalidades implementadas

| Requisito | Implementación |
|---|---|
| RF01 | Registrar contenedor en el ABB. |
| RF02 | Generar identificador aleatorio único entre 1 y 100. |
| RF03 | Buscar por identificador y mostrar los datos. |
| RF04 | Actualizar el estado del contenedor. |
| RF05 | Recorridos recursivos preorden, inorden y postorden. |
| RF06 | Contar los contenedores registrados. |
| RF07 | Calcular el peso total en toneladas. |
| RF08 | Eliminar un contenedor conservando las propiedades del ABB. |
| RF09 | Consultar un intervalo, cantidad y peso acumulado. |
| RF10 | Consultar el identificador anterior y posterior al indicado. |

## Estados permitidos

1. Recibido.
2. En almacenamiento.
3. Listo para embarque.
4. Despachado.

## Explicación de los recorridos

- **Preorden:** muestra primero la raíz, luego el subárbol izquierdo y finalmente el derecho. Permite observar la estructura desde la raíz.
- **Inorden:** visita izquierda, raíz y derecha. En un ABB muestra los identificadores en orden ascendente, por eso se usa para el inventario ordenado.
- **Postorden:** visita izquierda, derecha y raíz. Se implementa de forma recursiva y es apropiado cuando se necesita procesar los hijos antes que el nodo padre; también es el orden utilizado para liberar los nodos.

## Pruebas que debe realizar el equipo

Antes de entregar, ejecutar el programa en el computador del equipo y tomar capturas propias donde se vean el comando, los datos, el resultado y el reloj del sistema. Guardarlas en `evidencias/`.

1. Compilar con GCC sin errores y mostrar el comando utilizado.
2. Registrar varios contenedores y comprobar que los identificadores no se repitan.
3. Buscar un identificador existente y uno que no exista.
4. Actualizar el estado de un contenedor.
5. Mostrar los tres recorridos.
6. Comprobar el conteo y el peso total.
7. Probar eliminación de un nodo hoja, un nodo con un hijo y un nodo con dos hijos. Para preparar cada caso, registrar suficientes contenedores y observar el árbol con el recorrido inorden.
8. Consultar un intervalo con resultados y otro sin resultados; comprobar cantidad y peso.
9. Consultar anterior y posterior, incluyendo un caso en que alguno no exista.
10. Probar entradas no válidas y salir del programa para comprobar el mensaje de liberación de memoria.

**Importante:** las capturas de esta carpeta deben ser tomadas por los integrantes en su propio computador. No se incluyen imágenes simuladas como si fueran pruebas reales.

## Integrantes

Completar antes de publicar:

- Nombre completo del integrante 1: ______________________________
- Nombre completo del integrante 2 (si aplica): ______________________________
- Si el trabajo es individual, escribir expresamente: Trabajo individual.

## Publicación en GitHub

1. Crear un repositorio público o dar acceso al docente.
2. Subir `main.c`, `arbol.c`, `arbol.h`, `README.md` y la carpeta `evidencias/` con las capturas reales.
3. No subir el ejecutable `contenedores.exe`, archivos temporales ni archivos del compilador.
4. Verificar que el repositorio se pueda descargar y compilar siguiendo las instrucciones anteriores.
5. Enviar al docente la URL del repositorio.

## Nota

El código fuente no contiene comentarios, de acuerdo con la indicación del documento del proyecto. Las explicaciones se encuentran en este README.
