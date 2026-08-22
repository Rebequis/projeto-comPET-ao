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
    CLR_GPIO;   // Limpa Linhas
    
    static unsigned long db_timer = 0;
    static entrada leitura_anterior = 0;
    static entrada executado = 0;

    entrada leitura_atual = 0;
    for (int l = 0; l < QNT_LIN; l++) {
        digitalWrite(PINO_L0 - l, 1);
        leitura_atual.value |= (LER_GPIO & MASK_COL) << (l * 3);
        digitalWrite(PINO_L0 - l, 0);
    }

    if (leitura_atual.value != leitura_anterior.value) {
        leitura_anterior = leitura_atual;
        executado = 0;
        db_timer = millis();
    }

    if (millis()-db_timer < DEBOUNCE_DELAY || executado.value) return 0;

    executado.value = leitura_atual.value;
    return executado;
}

void botoes_update() {
    // TODO: código que roda a cada ciclo do loop()
}
