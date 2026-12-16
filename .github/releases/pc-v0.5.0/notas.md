## Sabiaguaba · PC 0.5.0 alpha

[Baixe o jogo para Linux x86-64](https://github.com/kklielfp/MareAlta/releases/download/pc-v0.5.0/MareAlta-0.5.0-Linux-x86_64.zip). O pacote inclui o executável, o código-fonte e os áudios de torcida. Requer SDL2, OpenGL e EGL.

```bash
cd ~/Downloads &&
unzip -n MareAlta-0.5.0-Linux-x86_64.zip -d MareAlta-0.5.0 &&
cd MareAlta-0.5.0/MareAlta &&
chmod +x mare-alta jogar.sh &&
./jogar.sh
```

Escolha a **Brasília 1600** na garagem com A/D. A cor 3 é amarela. Os sete carros receberam detalhes próprios. O cenário ganhou novos reflexos nos vidros, sombras de edifícios e ondas no mar.

Mantenha `fonte.bin` e a pasta `torcidas/` junto ao executável. Ao abrir a versão 0.5.0 pela primeira vez, o jogo importa o progresso de `~/.mare-alta-v3` para `~/.mare-alta-v4` e preserva o arquivo antigo.

### Da orla às dunas

O mapa principal agora tem **8,64 km e 16 destinos**. No Rolê Livre, abra o mapa com **Tab**, escolha um ponto com **W/S** e pressione **Enter** para viajar. Cada descoberta vale R$ 250 na primeira visita.

| Ponto | O que explorar |
| --- | --- |
| 13 · Porto das Jangadas | Píer e velas coloridas |
| 14 · Ponte da Foz | Estais e iluminação refletida no asfalto molhado |
| 15 · Dunas da Sabiaguaba | Curvas na avenida paralela ao sul |
| 16 · Parque Eólico | Turbinas em movimento |

![Brasília amarela atravessando a Ponte da Foz à noite na chuva](https://raw.githubusercontent.com/kklielfp/MareAlta/pc-v0.5.0/docs/Ponte-da-Foz.png)

O Castelão continua como mapa separado. O Android permanece na versão 0.3.2-mobile.2.

A compilação passou nos testes automatizados em EGL. O desempenho em GPUs integradas ainda precisa ser medido.
