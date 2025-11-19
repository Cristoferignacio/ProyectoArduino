# 🗣️ Tablero de Comunicación Emocional (Arduino TFT)

Este proyecto es un dispositivo de **Comunicación Aumentativa y Alternativa mediante un peluche** diseñado para ayudar a personas con dificultades del habla a expresar sus emociones y necesidades básicas de forma visual.

El sistema utiliza un Arduino y una pantalla táctil TFT para mostrar estados de ánimo y opciones mediante gráficos geométricos generados por código, eliminando la necesidad de cargar imágenes desde una tarjeta SD.

## ✨ Características Principales

* **Interfaz Simple:** Navegación táctil intuitiva (Toque izquierdo: Anterior / Toque derecho: Siguiente).
* **13 Estados de Comunicación:**
  * **Emociones:** Feliz, Triste, Sorprendido, Enojado, Asustado.
  * **Necesidades:** Hambre, Ir al baño, Sueño, Frío, Ayuda.
  * **Acciones/Respuestas:** Quiero Jugar, Sí, No.
* **Gráficos Vectoriales:** Renderizado en tiempo real de íconos (balón de fútbol, manzana, caras, checks) lo que hace el sistema rápido y ligero.
* **Personalizable:** Código abierto para modificar colores, sensibilidad táctil y textos.

## 🛠️ Hardware Necesario

* **Placa:** Arduino UNO 
* **Pantalla:** TFT LCD Touch Shield" (controlador compatible con MCUFRIEND).
* **Cable:** USB para alimentación y programación.

## 📚 Librerías Requeridas

Para compilar este proyecto necesitas instalar las siguientes librerías desde el **Gestor de Librerías** del IDE de Arduino:

1.  **Adafruit_GFX** (Gráficos base).
2.  **MCUFRIEND_kbv** (Controlador de pantalla).
3.  **TouchScreen** (Manejo del panel táctil).


🚀 Instrucciones de Uso
Encender: Conecta el peluche a una bateria (utiliza bateria 9V).

Inicio: Verás la pantalla de bienvenida ("Hola, soy Ian"). Toca la pantalla para comenzar.

Navegación:

Toca la mitad izquierda (< 50%) para volver a la opción anterior.

Toca la mitad derecha (> 50%) para avanzar a la siguiente opción.

Ciclo: Las opciones rotan infinitamente para facilitar el acceso si el usuario se pasa de largo.

🎨 Detalles de Diseño
El código no utiliza bitmaps. Todos los elementos se dibujan matemáticamente:

Balón de fútbol: Generado mediante cálculo trigonométrico de pentágonos.

Caras: Círculos y arcos dinámicos.

Iconos de estado: Manzanas, nubes y símbolos de verificación dibujados con primitivas geométricas.