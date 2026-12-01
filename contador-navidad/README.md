# 🎄 Contador de Adviento con Arduino

Un Arduino Uno y una pantalla LCD 16x2 I2C que muestran cuántos días faltan para Navidad.

## Conexiones
| LCD I2C | Arduino Uno |
|---------|-------------|
| GND | GND |
| VCC | 5V |
| SDA | A4 |
| SCL | A5 |

## Programarlo
1. Instala la librería **LiquidCrystal I2C** en el Gestor de librerías.
2. Sube `contador_navidad.ino`.
3. En Tinkercad: Código → Texto → pega el código → Iniciar simulación.

El código viene en modo prueba (**1 segundo = 1 día**). Para usarlo de verdad, cambia `MS_POR_DIA = 1000` por `MS_POR_DIA = 86400000UL`.
Si no se ve texto, cambia la dirección `0x27` por `0x3F`.

Página del proyecto: https://saurondroner.github.io/el-taller/contador-navidad.html

📺 Vídeo: https://youtu.be/BCvPRRDuOJc
