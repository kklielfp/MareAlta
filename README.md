# Maré Alta · PC

Jogo de corrida em Fortaleza. Versão 0.3.0 para Linux x86-64, com C++17, SDL2 e OpenGL.

## Compilar e jogar

Instale g++, SDL2 e as bibliotecas OpenGL e EGL. Na raiz da branch PC, execute

```bash
./build.sh
./jogar.sh
```

Para testar sem abrir uma janela, execute `./mare-alta --teste` com suporte EGL sem superfície. Mantenha `fonte.bin` ao lado do executável.

Consulte o [guia de controles e modos](LEIA-ME.txt).

## Desenvolvimento

Esta branch usa o renderizador de desktop. A branch Android mantém seu próprio código e histórico. Trabalhe em diretórios separados com Git worktree. Para levar uma correção de uma plataforma à outra, adapte e teste a mudança na branch de destino.
