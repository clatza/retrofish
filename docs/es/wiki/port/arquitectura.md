# Arquitectura

```mermaid
flowchart TB
  subgraph Nucleo["Núcleo compartido (C++)"]
    SF["Stockfish 11 recortado<br/>un hilo, sin UCI ni E/S"]
    API["API mínima<br/>posición · jugadas legales · pensar(tiempo o nodos)"]
    SF --> API
  end
  subgraph Plataforma["Capa por consola"]
    T["Timer y memoria"]
    GUI["Interfaz: tablero, control, menús"]
    B["Modo benchmark"]
  end
  API --> GUI
  API --> B
  T --> SF
```

## Interfaz común (`ui/`)

- `ui/motor.{h,cpp}`: capa delgada sobre Stockfish (partida, jugadas legales, notación algebraica,
  fin de partida, búsqueda en segundo plano con nivel 1 a 8).
- `ui/juego.{h,cpp}`: tablero, menú, coronación y panel, dibujados en un búfer RGB565 de 640×480.
- `ui/recursos.h`: fuente, piezas y pez, generados por `tools/ui_recursos.py`.
- Cada consola aporta solo la lectura del control y la copia del búfer a pantalla
  (por ejemplo `platform/dreamcast/ajedrez.cpp`). `ui/pc/prueba.cpp` permite probarla en PC.

## Cambios previstos al motor

- Quitar hilos (`std::thread`) y la interfaz UCI.
- Sustituir el reloj del sistema por el timer de cada consola.
- Reducir tabla de transposición y tablas de peones y material para que quepan.
- Compilar sin excepciones ni RTTI para reducir el tamaño del ejecutable.

## Interfaz de cada juego

Las reglas y la validación de jugadas salen del propio Stockfish, así que cada interfaz solo dibuja,
lee el control y llama a la API.
