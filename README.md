# Projeto ESP32

Projeto dividido em 3 módulos independentes:
- **Áudio** (`lib/audio/`)
- **Tela** (`lib/tela/`)
- **Botões** (`lib/botoes/`)

## Como rodar

1. Instale o [PlatformIO](https://platformio.org/) (extensão do VSCode)
2. Abra a pasta do projeto no VSCode
3. Conecte o ESP32 via USB
4. Clique em "Upload" (seta →) na barra inferior do PlatformIO

## Estrutura

```
projeto-esp32/
├── platformio.ini      # configurações do projeto e bibliotecas
├── src/
│   └── main.cpp         # junta os 3 módulos (setup/loop)
├── lib/
│   ├── audio/            # módulo de áudio
│   ├── tela/              # módulo de tela
│   └── botoes/            # módulo de botões
└── include/
```

## Como contribuir

Veja o arquivo [CONTRIBUTING.md](./CONTRIBUTING.md) com o passo a passo do fluxo de trabalho em equipe.
