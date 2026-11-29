# CYBER HAIRCLIP ⚡ Pinza de pelo con pantalla (ESP32 + Arduino)

Pinza de pelo cyberpunk con una pantalla OLED que muestra el texto que tú quieras. Lo cambias desde el móvil, sin apps y sin internet: la pinza crea su propia red WiFi y una página web.

## Piezas
- Seeed Studio **XIAO ESP32C3**
- Pantalla **OLED 0,91" 128x32 SSD1306** (I2C)
- Batería **LiPo 3,7 V ~400 mAh con placa de protección** (que admita carga a 380 mA)
- Interruptor pequeño, cable fino, tubo termorretráctil, pegamento caliente y una pinza de pelo grande

## Conexiones
| OLED | XIAO ESP32C3 |
|------|--------------|
| VCC  | 3V3 |
| GND  | GND |
| SDA  | D4  |
| SCL  | D5  |

Batería: cable rojo → interruptor → **BAT+**, cable negro → **BAT-** (contactos de la parte de abajo de la placa). ¡No inviertas la polaridad!

## Programarla
1. Arduino IDE → Preferencias → URLs adicionales:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. Gestor de placas: instala **esp32** (Espressif Systems) y elige la placa **XIAO_ESP32C3**.
3. Gestor de librerías: instala **Adafruit SSD1306** y **Adafruit GFX Library**.
4. Abre `cyber_hairclip.ino`, cambia la clave del WiFi y súbelo.

## Cómo se usa
1. Enciende la pinza.
2. Conéctate desde el móvil a la red WiFi **CyberClip** (clave por defecto: `cyber1234`). Si el móvil avisa de que no hay internet, dile que se quede conectado.
3. Abre el navegador y entra en **http://192.168.4.1**
4. Escribe tu texto, elige el efecto (Fijo, Desplazar, Parpadeo o Glitch) y pulsa **ENVIAR**.

El texto se guarda aunque apagues. El WiFi se apaga solo a los 5 minutos para ahorrar batería; para cambiar el texto otra vez, apaga y enciende.

## Seguridad
- Usa siempre una LiPo con placa de protección.
- Para cargar, deja el interruptor **encendido**, y nunca la cargues puesta en el pelo ni sin vigilar.
- Si la batería se hincha o se calienta mucho, deja de usarla.
- Aísla bien todas las soldaduras y no la mojes.

📺 Vídeo completo con el montaje paso a paso: https://www.youtube.com/watch?v=hoIBuB7kjsA
