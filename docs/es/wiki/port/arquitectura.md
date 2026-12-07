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

## Cambios previstos al motor

- Quitar hilos (`std::thread`) y la interfaz UCI.
- Sustituir el reloj del sistema por el timer de cada consola.
- Reducir tabla de transposición y tablas de peones y material para que quepan.
- Compilar sin excepciones ni RTTI para reducir el tamaño del ejecutable.

## Interfaz de cada juego

Las reglas y la validación de jugadas salen del propio Stockfish, así que cada interfaz solo dibuja,
lee el control y llama a la API.
