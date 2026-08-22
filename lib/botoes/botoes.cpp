#include "botoes.h"
#include <Arduino.h>

const char[64] simbolos = {0};

void botoes_init() {
    // TODO: pessoa responsável pelos botões implementa aqui
    // Ex: configurar pinMode dos botões, debounce, etc.
    
    pinMode(PINO_1, INPUT);
    pinMode(PINO_2, INPUT);
    pinMode(PINO_3, INPUT);
    pinMode(PINO_4, INPUT);
    pinMode(PINO_5, INPUT);
    pinMode(PINO_6, INPUT);
    pinMode(PINO_DELETE, INPUT);
    pinMode(PINO_ESPACO, INPUT);
    pinMode(PINO_CONFIRMA, INPUT);
    
    
    Serial.println("Botoes: inicializado (placeholder)");
}

entrada botoes_read_keyboard() {
    CLR_GPIO;
    entrada x = LER_GPIO;
}

void botoes_update() {
    // TODO: código que roda a cada ciclo do loop()
}
