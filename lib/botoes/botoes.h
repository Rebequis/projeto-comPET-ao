#ifndef BOTOES_H
#define BOTOES_H

#define DEBOUNCE_DELAY 10

// ATENÇÃO: OS GPIO dedicados ao teclado estão listadas a seguir.

// Definições para as linhas e colunas do teclado matricial
// GPIO: L0 LSB
#define PINO_L0 0       // Pinos de linhas
#define PINO_L1 1
#define PINO_L2 2
#define PINO_C0 6       // Pinos de colunas
#define PINO_C1 7
#define PINO_C2 8
// GPIO: C2 MSB

#define QNT_LINHAS 3        // Macro auxiliar
#define QNT_COLUNAS 3       // Macro auxiliar

// Valor correto para manipulação bit a bit. Agora, a máscara é montada automaticamente.
#define MASCARA_LINHAS  (((uint32_t) 1 << PINO_L0) | ((uint32_t) 1 << PINO_L1) | ((uint32_t) 1 << PINO_L2))
#define MASCARA_COLUNAS (((uint32_t) 1 << PINO_C0) | ((uint32_t) 1 << PINO_C1) | ((uint32_t) 1 << PINO_C2))

// #define BIT_1  1        //  0000 0000 0001
// #define BIT_2  2        //  0000 0000 0010
// #define BIT_3  4        //  0000 0000 0100
// #define BIT_4  8        //  ...
// #define BIT_5  16
// #define BIT_6  32
// #define BIT_DELETE 64
// #define BIT_ESPACO 128
// #define BIT_CONFIRMA 256

//     MSB                                 LSB
// x = 0000 0000 0000 00cc clll 0000 0000 0000
// x = 0000 0000 0000 0000 0000 0000 00cc clll
// x >> PINO_L0 (12)
// 1111 1111 1111 1100 0000 1111 1111 1111 = ~0003F000           /* Alterar esse número de acordo com o L0 usado */
// 1100 0011 0110 0010 0011 1000 0000 0100
// 1100 0011 0110 0000 0000 1000 0000 0100
#define LER_GPIO() ( (uint32_t) READ_PERI_REG(GPIO_IN_REG) )            /* Testar se o READ_PERI_REG funciona. */
#define CLR_GPIO() ( REG_WRITE(GPIO_OUT_W1TC_REG, MASCARA_LINHAS) )     /* Pesquisar para não matar o ESP */
//#define CLR_GPIO (WRITE_REG(GPIO, LER_GPIO & ~0x0003F000))            /* Pesquisar o nome/uso correto de WRITE_REG */

// Struct "Teclado": responsável por interpretar as entradas recebidas pelo teclado.
typedef union {
	uint16_t valor;
	struct {
		unsigned int B1 : 1;
		unsigned int B2 : 1;
		unsigned int B3 : 1;
		unsigned int B4 : 1;
		unsigned int B5 : 1;
		unsigned int B6 : 1;
		unsigned int DELETE : 1;
		unsigned int ESPACO : 1;
		unsigned int CONFIRMA : 1;
	} botoes;
} Teclado;

// Inicializa o módulo de botões (chamado uma vez no setup())
void botoes_init();

// Realiza a leitura do GPIO, com filtro. Não sabia do inline, achei interessante.
static inline uint8_t read_gpio() {
    // Deixei o 0 desse PINO_C0 - 0 só para facilitar o entendimento da lógica
    // Aqui, extraimos de "v" o valor posicional de cada coluna e retornamos como um char, organizado como C2,C1 e C0.
    // Ex:
    // Se a leitura foi "0AB0 C000", A como MSB, separamos em:
    // 0A00 0000, 00B0 0000, 0000 C000
    // ao shiftar: 0000 0A00, 0000 00B0, 0000 000C
    // ao usar or: 0000 0ABC
    // Esse valor já está pronto para leitura de colunas.
    uint8_t _v = LER_GPIO() & MASCARA_COLUNAS;
    return ( ((_v >> (PINO_C0 - 0)) & (0x01)) | ((_v) & (0x02)) | ((_v >> (PINO_C2 - 2)) & (0x04)));
}

// Executa o loop For de acesso ao teclado matricial
Teclado botoes_read_keyboard();

// Atualiza o módulo de botões (chamado toda vez no loop())
void botoes_update();

#endif
