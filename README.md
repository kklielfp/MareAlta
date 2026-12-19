# Maré Alta

**Fortaleza Viva · PC 0.6.1 alpha** · Corrida e exploração offline em Fortaleza.

[Baixar para Linux x86-64](https://github.com/kklielfp/MareAlta/releases/download/pc-v0.6.1/MareAlta-0.6.1-Linux-x86_64.zip) · [Ver a release e o SHA-256](https://github.com/kklielfp/MareAlta/releases/tag/pc-v0.6.1)

![Hilux com paredão RGB na Ponte da Foz](docs/Hilux-RGB.png)

Visite os **18 pontos turísticos** no Rolê Livre para liberar a **Hilux 4x4**. A garagem permite remover e reinstalar o paredão. Use **P** para ligar ou desligar a batida e **L** para trocar as cores à noite. Comece com o volume baixo.

![Brasília amarela junto às jangadas ao pôr do sol](docs/Brasilia-Amarela.png)

Na **Garagem**, use **A/D** na primeira linha para escolher a **Brasília 1600**. A cor 3 é o amarelo original. Para tirar fotos, pressione **F2** ao volante e gire a câmera com **A/D**.

## Baixar e jogar

| Plataforma | Download | Requisitos |
| --- | --- | --- |
| **PC** | **[Linux com torcidas · ZIP](https://github.com/kklielfp/MareAlta/releases/download/pc-v0.6.1/MareAlta-0.6.1-Linux-x86_64.zip)** | Linux x86-64, SDL2, OpenGL e EGL |
| **Celular** | **[Android 0.4.0 · APK de teste](https://github.com/kklielfp/MareAlta/blob/Android/README.md#instalar-e-jogar)** | Android 8.0 ou superior, OpenGL ES 3.0 |

[Ver todas as versões](https://github.com/kklielfp/MareAlta/releases)

### Linux · Gentoo e outras distribuições

Baixe o **ZIP para Linux com torcidas** na tabela. Se o arquivo estiver em `~/Downloads`, copie este bloco no terminal para extrair e jogar.

```bash
cd ~/Downloads &&
unzip -n MareAlta-0.6.1-Linux-x86_64.zip -d MareAlta-0.6.1 &&
cd MareAlta-0.6.1/MareAlta &&
chmod +x mare-alta jogar.sh &&
./jogar.sh
```

**Para jogar de novo**, basta executar este comando.

```bash
~/Downloads/MareAlta-0.6.1/MareAlta/jogar.sh
```

Mantenha `fonte.bin` e a pasta `torcidas/` junto ao executável. Ao abrir a versão 0.6.1 pela primeira vez, o jogo importa o progresso de `~/.mare-alta-v4` para `~/.mare-alta-v5` e preserva o arquivo antigo.

### Da orla às dunas

O mapa principal agora tem **8,64 km e 18 destinos**. No Rolê Livre, abra o mapa com **Tab**, escolha um ponto com **W/S** e pressione **Enter** para viajar. Cada descoberta vale R$ 250 na primeira visita.

| Ponto | O que explorar |
| --- | --- |
| 13 · Porto das Jangadas | Píer e velas coloridas |
| 14 · Ponte da Foz | Estais e iluminação refletida no asfalto molhado |
| 15 · Dunas da Sabiaguaba | Curvas na avenida paralela ao sul |
| 16 · Parque Eólico | Turbinas em movimento |
| 17 · Cais do Mucuripe | Guindastes e contêineres |
| 18 · Palco da Praia | Palco iluminado junto à orla |

![Brasília amarela atravessando a Ponte da Foz à noite na chuva](docs/Ponte-da-Foz.png)

O Castelão continua como mapa separado.

### A Voz das Arquibancadas · PC 0.4.3

Use fones e aproxime o carro das torcidas no Castelão. O som acompanha a direção do carro, fica abafado no cockpit e reage ao placar. Use **R** para desligar a rádio.

As vozes locais se alternam em trechos de até 30 segundos, com batucadas entre as respostas. O ZIP já inclui os dois cantos em 8 bits, as vaias e a comemoração de gol. Pressione **T** ao volante para alternar entre as gravações e a bateria sintetizada.

### Castelão e clima no PC

![Largada em Rolê Livre diante do Castelão durante a chuva, com as torcidas dos dois lados da pista](docs/castelao.webp)

- No menu, selecione **Castelão**. Use **A/D** e **Enter** para disputar duas voltas contra cinco rivais ou explorar o circuito em **Rolê Livre**.
- Para se classificar, vença o **Rei da Orla** em menos de 210 segundos. Se usar o Uno, retire a escada na garagem antes da classificatória.
- Em **Ajustes**, escolha **Dinâmico** e **Luz · Ciclo**. O céu fecha aos poucos e a pista continua molhada depois da chuva. **F3** mostra a intensidade da chuva e a água no asfalto.
- O ciclo de luz dura dez minutos ao volante. A pausa, o mapa e o modo foto congelam o ciclo.

### Android

**Antes de atualizar:** use **Ajustes → Exportar** e guarde o arquivo fora da pasta do jogo. A assinatura do APK mudou. Se o Android pedir para desinstalar a versão anterior, confira o backup primeiro.

1. Siga as [instruções do Android 0.4.0](https://github.com/kklielfp/MareAlta/blob/Android/README.md#instalar-e-jogar) para baixar e abrir o APK.
2. Toque em **Instalar** ou **Atualizar**. Se o Android pedir autorização, permita a instalação para o aplicativo que abriu o arquivo e revogue a permissão depois.
3. Abra **Maré Alta** na horizontal. Para jogar com dois polegares, entre em **Ajustes** e toque em **Pedal manual** para ativar a aceleração automática.

O APK já é o instalador. Abra o arquivo diretamente, sem descompactar.

## Controles

| Ação | Linux | Android |
| --- | --- | --- |
| Acelerar e frear ou dar ré | W e S | Gás e Freio |
| Virar | A e D | Setas |
| Drift | Espaço | Drift |
| Nitro | Shift | Nitro |
| Mudar câmera | C | Câm |
| Mapa no Rolê Livre da Orla | Tab | Mapa |
| Pausar | Esc | Pausa |

[Guia do jogo no PC](LEIA-ME.txt) · [Android e transferência de progresso](https://github.com/kklielfp/MareAlta/blob/Android/README.md)

<details>
<summary>Baixou o código-fonte pelo botão Code? Veja como compilar no Linux</summary>

O ZIP de código-fonte precisa ser compilado. Instale g++ com C++17, SDL2, OpenGL e EGL. Para obter a versão 0.6.1 com curl e unzip, execute em uma pasta de trabalho livre.

```bash
curl -fL https://codeload.github.com/kklielfp/MareAlta/zip/refs/tags/pc-v0.6.1 -o MareAlta-fonte.zip &&
unzip -n MareAlta-fonte.zip &&
cd MareAlta-pc-v0.6.1 &&
sh build.sh &&
sh jogar.sh
```

Se já extraiu o código da branch PC, abra a pasta que contém `build.sh` e execute `sh build.sh && sh jogar.sh`.

A branch principal [PC](https://github.com/kklielfp/MareAlta/tree/PC) usa OpenGL de desktop. A branch [Android](https://github.com/kklielfp/MareAlta/tree/Android) tem histórico independente e usa OpenGL ES.

</details>
