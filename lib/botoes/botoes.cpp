#include "botoes.h"
#include <Arduino.h>

// TODO: Popular com os símbolos
// Vetor de símbolos
const char simbolos[64] = {0};

void botoes_init() {
    // Configuração de pinagem
    pinMode(PINO_L0, OUTPUT);
    pinMode(PINO_L1, OUTPUT);
    pinMode(PINO_L2, OUTPUT);
    pinMode(PINO_C0, INPUT_PULLDOWN);
    pinMode(PINO_C1, INPUT_PULLDOWN);
    pinMode(PINO_C2, INPUT_PULLDOWN);

    // Inicialização da Serial
    Serial.begin(9600);
    Serial.println("Botoes: inicializado (placeholder)");
}

Teclado botoes_read_keyboard() {
    
    static unsigned long timer_db = 0;
    static Teclado leitura_anterior = {0};      // Última leitura completa
    static Teclado leitura_executada = {0};     // Valida se a leitura foi executada ou não

    CLR_GPIO();                         // Limpa linhas
    Teclado leitura_atual = {0};        // Nova leitura

    
    const uint8_t PINOS_LINHAS[QNT_LINHAS] = { PINO_L0, PINO_L1, PINO_L2 };
    for (int l = 0; l < QNT_LINHAS; l++) {
        digitalWrite(PINOS_LINHAS[l], 1);
        leitura_atual.value |= ((uint16_t) read_gpio()) << (l * QNT_COLUNAS);
        digitalWrite(PINOS_LINHAS[l], 0);
    }

    // Com a operação de shift, a variável teclado será organizada assim::
    // ENT SPC DEL B6 B5 B4 B3 B2 B1
    // Acima é a ordem esperada. Então a montagem do teclado deverá corresponder a:
    //   .  C0  C1  C2
    //  L0  B1  B2  B3
    //  L1  B4  B5  B6
    //  L2  DEL SPC ENT

    if (leitura_atual.valor != leitura_anterior.valor) {
        leitura_anterior.valor = leitura_atual.valor;
        leitura_executada.valor = 0;
        timer_db = millis();
    }

    // Retorna 0 se o debounce não foi validado ou a ação já foi executada
    if ( millis() - timer_db < DEBOUNCE_DELAY || leitura_executada.valor) return {0};

    leitura_executada.valor = leitura_atual.valor;
    return leitura_atual;
}

void botoes_update() {

    Teclado btn = botoes_read_keyboard();

    if(btn.valor /* Otimização: se há botão, já retorna true */){       
        if (btn.botoes.DELETE) { // Prioridade máxima
            Serial.println("Botão delete ressionado!");
            // Colocar lógica de apagar uma letra
        }
        
        else if (btn.botoes.CONFIRMA) {
            Serial.println("Botão de confirmar pressionado!");
            // Colocar lógica de escrita de linha
        }
        
        else if (btn.botoes.ESPACO) {
            Serial.println("Botão de espaco pressionado!");
            // Colocar lógica de escrita de char " "
        }
        
        else {
            // Aqui, a gente já consegue extrair os 6 últimos bits fazendo:
            uint8_t simbolo = (btn.valor & 0x3F); // bin: 0011 1111
            // E esse símbolo já é a combinação digitada, que vai ser jogada no vetor na forma:
            // simbolos[simbolo]
            
            // Colocar lógica de escrita de char "simbolos[simbolo]"

            /* if (btn.botoes.b1) Serial.print("B1 ");
            if (btn.botoes.B2) Serial.print("B2 ");
            if (btn.botoes.B3) Serial.print("B3 ");
            if (btn.botoes.B4) Serial.print("B4 ");
            if (btn.botoes.B5) Serial.print("B5 ");
            if (btn.botoes.B6) Serial.print("B6 "); */
        }
    }
}
