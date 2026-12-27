# Ryofeer — primer incremento funcional

Objetivo: Geode SDK 6.2.0, Geometry Dash 2.2091 Android ARM32/ARM64.

## Qué incluye esta entrega

- Botón Ryofeer en el menú de pausa del editor.
- Generador de layout 1.0 básico con bloque ID 1 y pincho ID 8.
- Deco geométrica inicial usando ID 2.
- Seleccionar todo y borrar selección.
- Undo/Redo a través del historial nativo del editor.
- Parser de comandos en español (`layout`, `deco`, `seleccionar todo`, `borrar`, `deshacer`, `rehacer`).
- Catálogo con los 1.606 IDs únicos extraídos del archivo `Object_IDs_2_level_string.txt`.

## Limitaciones conocidas

Esta es una primera base, no la IA completa solicitada. El parser ya existe, pero todavía no hay una ventana de chat con campo de texto ni un modelo de IA conectado. La Deco actual es geométrica y pequeña; no clasifica los 1.606 IDs por tipo porque el archivo aportado contiene IDs y datos de colocación, pero no nombres ni categorías visuales verificables. Por seguridad, el generador no selecciona IDs al azar de toda la lista (podría incluir triggers u objetos especiales).

El layout es una plantilla de inicio, no garantiza una dificultad Hard/Demon ni jugabilidad validada. Conviene probarlo en el editor y usar Undo si la distribución no encaja con el nivel.

## Compilación

Abrir el repositorio con el flujo de GitHub Actions existente. El workflow compila Android32 y Android64 y publica el artefacto `.geode`. La compilación no se ha ejecutado en este entorno porque aquí no está instalado el Geode SDK.
