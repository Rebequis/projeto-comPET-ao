#ifndef AUDIO_H
#define AUDIO_H

// Inicializa o módulo de áudio (chamado uma vez no setup())
void audio_init();

// Atualiza o módulo de áudio (chamado toda vez no loop())
void audio_update();

// Adicione aqui outras funções que o módulo de áudio precisar expor
// Ex: void audio_play(const char* arquivo);
//     void audio_set_volume(int volume);

#endif
