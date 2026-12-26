# Histórias animadas por código

Feito a seguir o vídeo [OPUS 5.6 agora cria qualquer ESTILO de VÍDEO](https://www.youtube.com/watch?v=bcSQOIU7Jrk), do canal LABS.

- `historias/cacareco/`: o short da rinoceronte Cacareco (São Paulo, 1959), com roteiro, cenas, som e fontes.
- `.claude/skills/rickclips-style-cpp/`: motor em C++ de [99phx/RickClips-Style](https://github.com/99phx/RickClips-Style), © LABS (github.com/paullabs). Ver `LICENSE`. Única alteração: correção para compilar com GCC em `cpp/raio.hpp`.
- `.claude/skills/historias-brasil/`: skill própria, com o fluxo e as correções aprendidas.

Trocar pela sua voz e renderizar:

```bash
.claude/skills/rickclips-style-cpp/historia.sh voz historias/cacareco gravacao.m4a
```

```bash
.claude/skills/rickclips-style-cpp/historia.sh som historias/cacareco
```

```bash
.claude/skills/rickclips-style-cpp/historia.sh final historias/cacareco
```

Precisa de g++ (ou clang) e FFmpeg. Depois de trocar a voz, acerte o `NQ` e os quadros em `plano.hpp`, `personagens.hpp` e `som.hpp`.
