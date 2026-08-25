#include "botoes.h"
#include <Arduino.h>

const char simbolos[64] = {0};

void botoes_init() {
    // TODO: pessoa responsável pelos botões implementa aqui
    // Precisa pinos em sequência
    for (int l = 0; l < QNT_LIN; l++) {
        pinMode(PINO_L0 - l, OUTPUT);
        digitalWrite(PINO_L0 - l, LOW); 
    }

    pinMode(PINO_C0, INPUT_PULLDOWN);
    pinMode(PINO_C0 + 1, INPUT_PULLDOWN);
    pinMode(PINO_C0 + 2, INPUT_PULLDOWN);
    Serial.begin(9600);
    Serial.println("Botoes: inicializado (placeholder)");
    
    // pinMode(PINO_1, INPUT);
    // pinMode(PINO_2, INPUT);
    // pinMode(PINO_3, INPUT);
    // pinMode(PINO_4, INPUT);
    // pinMode(PINO_5, INPUT);
    // pinMode(PINO_6, INPUT);
    // pinMode(PINO_DELETE, INPUT);
    // pinMode(PINO_ESPACO, INPUT);
    // pinMode(PINO_CONFIRMA, INPUT);
}

entrada botoes_read_keyboard() {
    CLR_GPIO;   // Limpa Linhas
    
    static unsigned long db_timer = 0;
    static entrada leitura_anterior = {0};
    static entrada executado = {0};

    entrada leitura_atual = {0};
    for (int l = 0; l < QNT_LIN; l++) {
        digitalWrite(PINO_L0 - l, 1);
        leitura_atual.value |= (LER_GPIO & MASK_COL) << (l * 3);
        digitalWrite(PINO_L0 - l, 0);
    }

    if (leitura_atual.value != leitura_anterior.value) {
        leitura_anterior = leitura_atual;
        executado = {0};
        db_timer = millis();
    }

    if (millis()-db_timer < DEBOUNCE_DELAY || executado.value) return {0};

    executado.value = leitura_atual.value;
    return executado;
}

void botoes_update() {
    // TODO: código que roda a cada ciclo do loop()
    entrada btn = botoes_read_keyboard();
    if(btn.value > 0){       
        if (btn.botoes.DELETE) { // Prioridade máxima
            Serial.println("Botão delete ressionado!");
            // Colocar lógica de apagar uma letra
        }
        
        else if (btn.botoes.CONFIRMA) {
            Serial.println("Botão de confirmar pressionado!");
        }
        
        else if (btn.botoes.ESPACO) {
            Serial.println("Botão de espaco pressionado!");
        }
        
        else {
            if (btn.botoes.b1) Serial.print("B1 ");
            if (btn.botoes.B2) Serial.print("B2 ");
            if (btn.botoes.B3) Serial.print("B3 ");
            if (btn.botoes.B4) Serial.print("B4 ");
            if (btn.botoes.B5) Serial.print("B5 ");
            if (btn.botoes.B6) Serial.print("B6 ");
        }
    }
}
