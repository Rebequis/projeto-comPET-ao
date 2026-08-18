#include <Arduino.h>
#include "audio.h"
#include "tela.h"
#include "botoes.h"

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("Iniciando projeto...");

    audio_init();
    tela_init();
    botoes_init();

    Serial.println("Setup concluido!");
}

void loop() {
    audio_update();
    tela_update();
    botoes_update();
}
