# Proyecciones OpenGL

Laboratorio de Computación Gráfica - UNSA

## Ejercicios

### Ejercicio 1: Proyección 3D
Visualización de objetos 3D con proyección ortogonal y perspectiva.
- **Controles**: `Espacio` o `P` para alternar entre proyecciones

### Ejercicio 2: Cámara Controlable
Escena con cámara controlable por teclado.
- **Controles**: `W/A/S/D` para mover, `Q/E` para acercar/alejar

### Ejercicio 3: Sistema Solar
Sistema solar con iluminación dinámica y cámara que sigue automáticamente a la Tierra.
- **Controles**: `+/-` para zoom, `W/S` para altura de cámara

### Ejercicio 4: Cámara Trackball
Cámara tipo trackball con mouse y gizmo de ejes de referencia (X rojo, Y verde, Z azul).
- **Controles**: Click izquierdo + arrastrar para rotar, rueda del mouse para zoom

## Compilación

```bash
g++ -o ejercicio-1 ejercicio-1.cpp -lGL -lGLU -lglut
g++ -o ejercicio-2 ejercicio-2.cpp -lGL -lGLU -lglut
g++ -o ejercicio-3 ejercicio-3.cpp -lGL -lGLU -lglut
g++ -o ejercicio-4 ejercicio-4.cpp -lGL -lGLU -lglut
```

## Requisitos

- OpenGL
- GLU
- GLUT / FreeGLUT
- Compilador C++ (g++)
