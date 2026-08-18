# Como contribuir

## Regra de ouro
- **Nunca** trabalhe direto na branch `main`
- Mexa **só** nos arquivos da sua pasta dentro de `lib/`

## Passo a passo

### 1. Antes de começar a trabalhar (todo dia)
No GitHub Desktop:
1. Mude para a branch `main`
2. Clique em `Fetch origin` e depois `Pull origin`
3. Volte para a sua branch (ex: `feature/audio`)
4. Vá em `Branch > Merge into current branch` e selecione `main`
   (isso traz pra sua branch o que os outros já finalizaram)

### 2. Crie sua branch (só na primeira vez)
1. Estando na `main`, clique em `Current Branch > New Branch`
2. Nomeie como:
   - `feature/audio` — responsável pelo áudio
   - `feature/tela` — responsável pela tela
   - `feature/botoes` — responsável pelos botões

### 3. Trabalhe só na sua pasta
- Áudio → arquivos dentro de `lib/audio/`
- Tela → arquivos dentro de `lib/tela/`
- Botões → arquivos dentro de `lib/botoes/`

Se precisar de uma biblioteca externa (ex: para o display), adicione em
`platformio.ini` na linha `lib_deps`, avisando o grupo.

### 4. Salve seu progresso (commit)
No GitHub Desktop, sempre que terminar uma parte:
1. Escreva uma mensagem curta explicando o que foi feito
   (ex: "adiciona leitura dos botoes com debounce")
2. Clique em `Commit to feature/...`
3. Clique em `Push origin`

Faça isso várias vezes, não precisa esperar terminar tudo pra commitar.

### 5. Quando sua parte estiver pronta
1. No GitHub Desktop, clique em `Create Pull Request`
2. No navegador, confira: base = `main`, compare = `feature/sua-parte`
3. Escreva o que foi implementado
4. Clique em `Create Pull Request`
5. Peça pra alguém do grupo revisar antes do merge

### 6. Ligando seu módulo no main.cpp
Se sua função de inicialização/atualização ainda não estiver sendo chamada
em `src/main.cpp`, adicione as linhas correspondentes no seu PR:

```cpp
void setup() {
    ...
    audio_init();   // ou tela_init() / botoes_init()
    ...
}

void loop() {
    ...
    audio_update();  // ou tela_update() / botoes_update()
    ...
}
```

## Se acontecer conflito no `main.cpp`
Como é o único arquivo que todo mundo mexe, pode dar conflito. Nesse caso:
1. O GitHub Desktop vai avisar quais arquivos têm conflito
2. Abra o arquivo, o Git marca assim:
   ```
   <<<<<<< HEAD
   codigo que já estava na main
   =======
   seu codigo novo
   >>>>>>> feature/sua-parte
   ```
3. Apague as marcações e deixe as duas partes juntas (geralmente é só
   manter as duas chamadas de função, uma embaixo da outra)
4. Salve, faça commit e push de novo
