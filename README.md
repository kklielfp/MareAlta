# Maré Alta

Corra pela Beira-Mar de Fortaleza, explore 12 pontos da cidade e dispute o Rei da Orla. Jogue offline no Linux ou no Android.

No **PC 0.4.3**, a vitória no Rei da Orla em menos de 3min30s libera o **Castelão**. A classificação da versão anterior continua valendo. O Android segue na edição 0.3.2-mobile.2.

## Baixar e jogar

| Plataforma | Download direto | Requisitos |
| --- | --- | --- |
| **PC** | **[Linux com torcidas · ZIP](https://raw.githubusercontent.com/kklielfp/MareAlta/PC/.github/releases/pc-v0.4.3-torcidas/MareAlta-0.4.3-Torcidas-Linux-x86_64.zip)** | Linux x86-64, SDL2, OpenGL e EGL |
| **Celular** | **[Baixar para Android · APK](https://raw.githubusercontent.com/kklielfp/MareAlta/PC/.github/releases/android-v0.3.2-mobile.2/MareAlta-Android-0.3.2-mobile.2.apk)** | Android 8.0 ou superior, OpenGL ES 3.0 |

[Ver todas as versões](https://github.com/kklielfp/MareAlta/releases)

### Linux · Gentoo e outras distribuições

Baixe o **ZIP para Linux com torcidas** na tabela. Se o arquivo estiver em `~/Downloads`, copie este bloco no terminal para extrair e jogar.

```bash
cd ~/Downloads &&
unzip -n MareAlta-0.4.3-Torcidas-Linux-x86_64.zip -d MareAlta-0.4.3-Torcidas &&
cd MareAlta-0.4.3-Torcidas/MareAlta &&
chmod +x mare-alta jogar.sh &&
./jogar.sh
```

**Para jogar de novo**, basta executar este comando.

```bash
~/Downloads/MareAlta-0.4.3-Torcidas/MareAlta/jogar.sh
```

Mantenha `fonte.bin` e a pasta `torcidas/` junto ao executável. O progresso fica em `~/.mare-alta-v3`.

### A Voz das Arquibancadas · PC 0.4.3

Use fones e aproxime o carro das torcidas no Castelão. O som acompanha a direção do carro, fica abafado no cockpit e reage ao placar. Use **R** para desligar a rádio.

As vozes locais se alternam em trechos de até 30 segundos, com batucadas entre as respostas. O ZIP já inclui os dois cantos em 8 bits, as vaias e a comemoração de gol. Pressione **T** ao volante para alternar entre as gravações e a bateria sintetizada.

### Castelão e clima no PC

![Caju 1.0 diante do Castelão durante a chuva, com as torcidas dos dois lados da pista](docs/castelao.jpg)

- No menu, selecione **Castelão**. Use **A/D** e **Enter** para disputar duas voltas contra cinco rivais ou explorar o circuito em **Rolê Livre**.
- Para se classificar, vença o **Rei da Orla** em menos de 210 segundos. Se usar o Uno, retire a escada na garagem antes da classificatória.
- Em **Ajustes**, escolha **Dinâmico** e **Luz · Ciclo**. O céu fecha aos poucos e a pista continua molhada depois da chuva. **F3** mostra a intensidade da chuva e a água no asfalto.
- O ciclo de luz dura dez minutos ao volante. A pausa, o mapa e o modo foto congelam o ciclo.

### Android

1. Toque em **Baixar para Android** na tabela e abra o APK baixado.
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

O ZIP de código-fonte precisa ser compilado. Instale g++ com C++17, SDL2, OpenGL e EGL. Para obter a versão 0.4.3 com curl e unzip, execute em uma pasta de trabalho livre.

```bash
curl -fL https://codeload.github.com/kklielfp/MareAlta/zip/refs/tags/pc-v0.4.3-torcidas -o MareAlta-fonte.zip &&
unzip -n MareAlta-fonte.zip &&
cd MareAlta-pc-v0.4.3-torcidas &&
sh build.sh &&
sh jogar.sh
```

Se já extraiu o código da branch PC, abra a pasta que contém `build.sh` e execute `sh build.sh && sh jogar.sh`.

A branch principal [PC](https://github.com/kklielfp/MareAlta/tree/PC) usa OpenGL de desktop. A branch [Android](https://github.com/kklielfp/MareAlta/tree/Android) tem histórico independente e usa OpenGL ES.

</details>
