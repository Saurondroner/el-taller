/*
  CYBER HAIRCLIP - pinza de pelo con pantalla
  ---------------------------------------------
  Placa:     Seeed Studio XIAO ESP32C3
  Pantalla:  OLED 0,91" 128x32 SSD1306 (I2C, dirección 0x3C)
  Batería:   LiPo 3,7 V con protección (400 mAh aprox.) soldada a los pads
             BAT+ / BAT- de la parte de abajo de la XIAO, con un interruptor en
             el cable rojo. La XIAO carga la batería por el USB-C (a ~380 mA)
             SOLO con el interruptor encendido. La batería debe admitir esa corriente.

  Conexiones (OLED -> XIAO):
    VCC -> 3V3      GND -> GND
    SDA -> D4       SCL -> D5

  Cómo se usa:
    1. Enciende la pinza.
    2. En el móvil, conéctate a la red WiFi "CyberClip" (clave: cyber1234).
       Si avisa de que no hay internet, dile que se quede conectado.
    3. Abre el navegador y entra en 192.168.4.1
    4. Escribe tu texto, elige el efecto y pulsa ENVIAR.
    El texto se guarda aunque apagues. El WiFi se apaga solo a los
    5 minutos para ahorrar batería (apaga y enciende para cambiar el texto).

  Librerías (Gestor de librerías): "Adafruit SSD1306" y "Adafruit GFX Library"
  Placa: paquete "esp32" de Espressif -> "XIAO_ESP32C3"
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- AJUSTES ----------
const char* RED_WIFI = "CyberClip";
const char* CLAVE    = "cyber1234";     // mínimo 8 caracteres. ¡Cámbiala!
const unsigned long WIFI_MINUTOS = 5;   // minutos con el WiFi encendido

Adafruit_SSD1306 pantalla(128, 32, &Wire, -1);
WebServer servidor(80);
Preferences memoria;

String texto = "CYBER";
int modo = 1;                 // 0 fijo, 1 desplazar, 2 parpadeo, 3 glitch
int x = 128;                  // posición del texto al desplazar
bool wifiEncendido = true;

// La fuente de la pantalla no tiene tildes: las quitamos
String limpiar(String s) {
  const char* con[] = {"á","é","í","ó","ú","Á","É","Í","Ó","Ú","ñ","Ñ","ü","Ü","¡","¿"};
  const char* sin[] = {"a","e","i","o","u","A","E","I","O","U","n","N","u","U","!","?"};
  for (int i = 0; i < 16; i++) s.replace(con[i], sin[i]);
  return s;
}

// ---------- LA PÁGINA WEB QUE VES EN EL MÓVIL ----------
const char PAGINA[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>CyberClip</title><style>
body{background:#0b0716;color:#fff;font-family:monospace;text-align:center;padding:30px}
h1{color:#ff2bd6;text-shadow:0 0 12px #ff2bd6}
input,select,button{font:inherit;font-size:20px;width:90%;padding:12px;margin:10px 0;
border-radius:10px;border:2px solid #00f0ff;background:#140d26;color:#fff}
button{background:#ff2bd6;border-color:#ff2bd6;font-weight:bold}
</style></head><body>
<h1>CYBER CLIP</h1>
<form action="/enviar">
<input name="t" maxlength="40" placeholder="Escribe tu texto" required>
<select name="m">
<option value="0">Fijo</option><option value="1" selected>Desplazar</option>
<option value="2">Parpadeo</option><option value="3">Glitch</option>
</select>
<button>ENVIAR</button></form></body></html>
)rawliteral";

void paginaInicio() {
  servidor.send(200, "text/html; charset=utf-8", PAGINA);
}

void recibirTexto() {
  if (servidor.hasArg("t")) {
    texto = limpiar(servidor.arg("t"));
    modo  = servidor.arg("m").toInt();
    memoria.putString("texto", texto);   // se guarda aunque apagues
    memoria.putInt("modo", modo);
    x = 128;
  }
  servidor.send(200, "text/html; charset=utf-8",
    "<body style='background:#0b0716;color:#00f0ff;font:24px monospace;text-align:center;padding:40px'>"
    "&iexcl;Enviado! <br><br><a style='color:#ff2bd6' href='/'>Volver</a></body>");
}

// ---------- SETUP ----------
void setup() {
  setCpuFrequencyMhz(80);                         // menos consumo
  Wire.begin();                                   // SDA = D4, SCL = D5
  pantalla.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  pantalla.setTextWrap(false);
  pantalla.setTextColor(SSD1306_WHITE);

  memoria.begin("clip", false);
  texto = memoria.getString("texto", "CYBER");
  modo  = memoria.getInt("modo", 1);

  WiFi.softAP(RED_WIFI, CLAVE);                   // la pinza crea su propia red
  servidor.on("/", paginaInicio);
  servidor.on("/enviar", recibirTexto);
  servidor.begin();

  // pequeña animación de arranque
  for (int i = 0; i < 128; i += 8) {
    pantalla.clearDisplay();
    pantalla.drawFastHLine(0, 15, i, SSD1306_WHITE);
    pantalla.drawFastHLine(128 - i, 16, i, SSD1306_WHITE);
    pantalla.display();
    delay(15);
  }
}

// ---------- LOOP ----------
void loop() {
  if (wifiEncendido) {
    servidor.handleClient();
    if (millis() > WIFI_MINUTOS * 60000UL) {      // apagar WiFi para ahorrar batería
      WiFi.softAPdisconnect(true);
      WiFi.mode(WIFI_OFF);
      wifiEncendido = false;
    }
  }
  dibujar();
}

// centrado si cabe; si es largo, se desplaza
int posicion(int ancho) {
  if (ancho <= 128) return (128 - ancho) / 2;
  x -= 2; if (x < -ancho) x = 128;
  return x;
}

void dibujar() {
  int ancho = texto.length() * 12;                // cada letra mide 12 px a tamaño 2
  pantalla.clearDisplay();
  pantalla.setTextSize(2);

  if (modo == 0) {                                // FIJO (si no cabe, se desplaza)
    if (ancho <= 128) {
      pantalla.setCursor((128 - ancho) / 2, 9);
    } else {
      pantalla.setCursor(x, 9);
      x -= 2; if (x < -ancho) x = 128;
    }
    pantalla.print(texto);
  }
  else if (modo == 1) {                           // DESPLAZAR
    pantalla.setCursor(x, 9);
    pantalla.print(texto);
    x -= 2; if (x < -ancho) x = 128;
  }
  else if (modo == 2) {                           // PARPADEO
    int px = posicion(ancho);                     // sigue moviéndose aunque parpadee
    if ((millis() / 400) % 2 == 0) {
      pantalla.setCursor(px, 9);
      pantalla.print(texto);
    }
  }
  else {                                          // GLITCH
    int dx = random(-3, 4), dy = random(-2, 3);
    pantalla.setCursor(posicion(ancho) + dx, 9 + dy);
    pantalla.print(texto);
    if (random(10) < 3) {                         // líneas de interferencia
      int y = random(32);
      pantalla.fillRect(0, y, 128, random(1, 3), SSD1306_INVERSE);
    }
  }

  pantalla.drawRect(0, 0, 128, 32, SSD1306_WHITE); // marco "cyber"
  pantalla.display();
  delay(20);
}
