# Maré Alta · Android 0.4.0

[Baixar o APK Android 0.4.0](https://github.com/kklielfp/MareAlta/raw/refs/heads/Android/MareAlta-Android.apk) · [SHA-256](SHA256SUMS) · [Compilação](https://github.com/kklielfp/MareAlta/actions/runs/50449886937)

Exporte o progresso antes de instalar. A assinatura mudou. Testado em Linux com Mesa, ainda sem validação em aparelho Android nesta versão.

Versão de teste para Android 8.0 ou posterior com OpenGL ES 3.0.
O APK universal inclui ARM de 32 e 64 bits e x86_64. Funciona offline. A imagem mantém a proporção 16:9 e pode deixar margens em telas mais largas.

## Novidades da edição de PC 0.6.1

- Visite os 18 pontos no Rolê Livre para liberar a Hilux 4x4. Na garagem, escolha a caçamba livre ou o paredão. Use SOM e RGB durante a partida com o paredão instalado.
- Brasília 1600, modelos revisados e Hilux rara no trânsito com áudio estéreo e efeito Doppler.
- Castelão como mapa secundário, com placar, torcidas e controle de som.

## Instalar e jogar

**Antes de atualizar**, use Ajustes → Exportar e guarde o arquivo fora da pasta do jogo. O APK de teste usa uma chave temporária por compilação. Se o Android recusar a atualização por assinatura diferente, confira o backup antes de desinstalar a versão antiga. Depois use Ajustes → Importar.


Abra MareAlta-Android.apk no celular. Se solicitado, permita a instalação apenas pelo aplicativo usado para abrir o arquivo. Depois, desative essa autorização. Também é possível instalar pelo computador com adb install -r MareAlta-Android.apk em um aparelho que já esteja conectado e autorizado.

- Toque na opção desejada. Segure as setas para dirigir e deslize entre os botões. Freio também engata a ré com o carro parado.
- Em Ajustes, toque em Pedal manual para ativar a aceleração automática. O botão de drift adicional à direita permite usar dois polegares. Freio e drift interrompem a aceleração.
- O câmbio é independente do pedal. No manual, M + e M - trocam marchas. A assistência de frenagem nos portais começa desligada.
- Toque no minimapa em Rolê Livre e escolha um destino. Na pausa, abra o modo foto e toque no centro para esconder ou mostrar os controles.
- Na garagem, toque no carro para trocar de modelo. No Uno, ligue a escada. Para competir no Rei da Orla, retire a escada.
- Se houver lentidão, toque na resolução em Ajustes até aparecer 800 × 450. Essa opção reduz a distância de desenho e desativa os reflexos da pista molhada.

## Levar o progresso do Linux para Android

Feche a edição Linux 0.6.1. No terminal, execute:

    cp "$HOME/.mare-alta-v5" "$HOME/MareAlta.sav"

Copie MareAlta.sav para o celular via USB. Abra Ajustes → Importar e escolha o arquivo. O arquivo principal tem 772 bytes. Ele contém dinheiro, garagem, carreira, visitas, recorde do Rei da Orla e classificação para o Castelão. Os outros tempos e as preferências gráficas ficam separados. Também aceita saves anteriores de 584 ou 676 bytes.

A importação válida substitui o progresso local. Faça uma cópia em Ajustes → Exportar antes de importar ou desinstalar. Uma nova compilação com outra chave de assinatura pode exigir desinstalação.

## Compilar em Linux x86_64

Use JDK 21, zip, NDK r27c, SDK Android 35 e Build Tools 35. Defina ANDROID_HOME para o diretório do SDK. Dentro da pasta deste README, crie uma chave própria uma única vez e guarde-a fora do projeto.

    export NDK="$ANDROID_HOME/ndk/27.2.12479018"
    export BT="$ANDROID_HOME/build-tools/35.0.0"
    export AJ="$ANDROID_HOME/platforms/android-35/android.jar"
    export KS="$HOME/mare-alta.p12"
    read -rs -p 'Senha da chave: ' KSPASS
    export KSPASS
    keytool -genkeypair -keystore "$KS" -alias mare -keyalg RSA -keysize 3072 -validity 12000 -dname "CN=Mare Alta Android" -storepass:env KSPASS
    bash build.sh
    unset KSPASS

O script verifica a assinatura e gera MareAlta-Android.apk. A chave privada da compilação de teste não acompanha o código.

## Teste fora do Android

Em Linux com Mesa, headers de EGL e GLES3 e g++, a partir da pasta do README:

    g++ -O1 -std=c++17 game/main.cpp -lEGL -lGLESv2 -o teste
    (cd assets && ../teste)

O teste usa EGL sem janela, um save temporário e capturas RGBA de 960 × 540 em /tmp. Verifica toque simultâneo, menus, pintura, mapa, chuva, freio, classificação e recusa de saves inválidos. A camada Java e os drivers de cada aparelho precisam de teste no Android.

