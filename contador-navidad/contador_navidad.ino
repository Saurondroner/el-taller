// ------------------------------------------------------------
// Contador de Adviento con Arduino Uno y LCD 16x2 I2C
// Muestra cuántos días faltan para Navidad: "Faltan 24 dias"...
// ------------------------------------------------------------
//
// Conexiones (LCD I2C -> Arduino Uno):
//   GND -> GND     VCC -> 5V     SDA -> A4     SCL -> A5
//
// Librería: "LiquidCrystal I2C" (Gestor de librerías)
// En Tinkercad funciona igual con la pantalla "LCD 16 x 2 (I2C)".

#include <Wire.h>                // Comunicación I2C
#include <LiquidCrystal_I2C.h>   // Control del LCD por I2C

// LCD en la dirección 0x27, 16 columnas y 2 filas
// (si no ves nada, prueba con 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Duración de un "día" en milisegundos.
// Simulación: 1000 ms (1 segundo = 1 día) para verlo rápido.
// En el proyecto real: 86400000UL (24 horas).
const unsigned long MS_POR_DIA = 1000;

// Último día del calendario de Adviento
const int DIA_FINAL = 24;

int diaActual = 0;                 // Días que han pasado
int faltanAnterior = -1;           // Último número mostrado
unsigned long ultimoCambio = 0;    // Momento del último cambio de día

// Borra la segunda línea y escribe un texto en ella
void escribirLinea2(const char* texto) {
  lcd.setCursor(0, 1);
  lcd.print("                ");   // 16 espacios
  lcd.setCursor(0, 1);
  lcd.print(texto);
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Contador Navidad");
  ultimoCambio = millis();
}

void loop() {
  // ¿Ha pasado un día?
  if (millis() - ultimoCambio >= MS_POR_DIA && diaActual < DIA_FINAL) {
    diaActual++;
    ultimoCambio += MS_POR_DIA;
  }

  int faltan = DIA_FINAL - diaActual;

  // Solo reescribimos la pantalla cuando cambia el número
  if (faltan != faltanAnterior) {
    faltanAnterior = faltan;
    char linea[17];
    if (faltan > 1) {
      snprintf(linea, sizeof(linea), "Faltan %d dias", faltan);
    } else if (faltan == 1) {
      snprintf(linea, sizeof(linea), "Falta 1 dia!");
    } else {
      snprintf(linea, sizeof(linea), "Feliz Navidad!");
    }
    escribirLinea2(linea);
  }
}
