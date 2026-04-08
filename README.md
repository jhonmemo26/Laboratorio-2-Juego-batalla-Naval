**Descripción general**
El proyecto consiste en un videojuego interactivo implementado sobre una matriz LED 8x8 bicolor, controlada por un ESP32. El juego está diseñado para dos jugadores y combina lógica de memoria, precisión y control mediante botones.

**Dinámica de Juego**
Jugador 1 – Configuración de posiciones

El Jugador 1 inicia el juego seleccionando 8 posiciones distintas dentro de la matriz LED.

- El desplazamiento se realiza mediante un cursor controlado por botones.
- Cada posición seleccionada se almacena en la memoria del sistema.
- Una vez completadas las 8 selecciones, el sistema cambia automáticamente al turno del Jugador 2.
- La transición se indica visualmente mostrando el número “2” en la matriz LED.

Jugador 2 – Fase de búsqueda

El Jugador 2 tiene como objetivo encontrar las posiciones previamente seleccionadas.

- Dispone de 10 intentos para adivinar las posiciones.
- Puede mover un cursor sobre la matriz y seleccionar cualquier celda en cada intento.

El sistema evalúa cada selección en tiempo real:

- Acierto: Si la posición coincide con una almacenada, se muestra un símbolo de verificación (✔).
- Fallo: Si la posición no coincide, se muestra una equis (✖).

Al finalizar los 10 intentos, el sistema muestra en la matriz LED el número total de aciertos obtenidos por el Jugador 2.
