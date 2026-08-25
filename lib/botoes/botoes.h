#ifndef BOTOES_H
#define BOTOES_H

// Definições para os botões
#define PINO_L0 0
#define PINO_C0 0
#define QNT_LIN 3
#define QNT_COL 3
#define MASK_COL 0x7
#define MASK_BOTOES 0x0003F000

#define DEBOUNCE_DELAY 10

#define BIT_1  1        //  0000 0000 0001
#define BIT_2  2        //  0000 0000 0010
#define BIT_3  4        //  0000 0000 0100
#define BIT_4  8        //  ...
#define BIT_5  16
#define BIT_6  32
#define BIT_DELETE 64
#define BIT_ESPACO 128
#define BIT_CONFIRMA 256

//     MSB                                 LSB
// x = 0000 0000 0000 00cc clll 0000 0000 0000
// x = 0000 0000 0000 0000 0000 0000 00cc clll
// x >> PINO_L0 (12)
// 1111 1111 1111 1100 0000 1111 1111 1111 = ~0003F000           /* Alterar esse número de acordo com o L0 usado */
// 1100 0011 0110 0010 0011 1000 0000 0100
// 1100 0011 0110 0000 0000 1000 0000 0100
#define LER_GPIO (READ_PERI_REG(GPIO_IN_REG) >> PINO_L0)                     /* Pesquisar o nome/uso correto de READ_REG */
#define CLR_GPIO REG_WRITE(GPIO_OUT_W1TC_REG, MASK_BOTOES)
//#define CLR_GPIO (WRITE_REG(GPIO, LER_GPIO & ~0x0003F000))      /* Pesquisar o nome/uso correto de WRITE_REG */

typedef union {
	unsigned int value;
	struct {
		unsigned int b1 : 1;
		unsigned int B2 : 1;
		unsigned int B3 : 1;
		unsigned int B4 : 1;
		unsigned int B5 : 1;
		unsigned int B6 : 1;
		unsigned int DELETE : 1;
		unsigned int ESPACO : 1;
		unsigned int CONFIRMA : 1;
	} botoes;
} entrada;

// Inicializa o módulo de botões (chamado uma vez no setup())
void botoes_init();

// Executa o loop For de acesso ao teclado matricial
entrada botoes_read_keyboard();

// Atualiza o módulo de botões (chamado toda vez no loop())
void botoes_update();

// Adicione aqui outras funções que o módulo de botões precisar expor
// Ex: bool botao_foi_pressionado(int botao);

#endif
