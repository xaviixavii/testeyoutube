---
name: historias-brasil
description: Faz shorts verticais de histórias reais e absurdas do Brasil, no visual da Cacareco (boneco 2D em mundo 3D, por código em C++). Use quando pedirem uma nova história para o canal "Brasil, Nem Te Conto", mudar a da Cacareco, trocar ou melhorar a voz, pôr uma pergunta na abertura, fazer título, descrição, foto de perfil ou banner do canal, ou renderizar o vídeo final.
---

# Histórias do Brasil

O motor é a skill `rickclips-style-cpp` (pasta ao lado, licença em `LICENSE`: uso livre em vídeos, não pode ser vendida). Leia o SKILL.md dela para os comandos. O exemplo completo está em `historias/cacareco`.

## Fluxo

1. História: fonte dupla para cada facto, guardada em `fontes.md`. O que não confirmar, corte.
2. Roteiro até 90 palavras: absurdo na primeira frase, lugar e ano, problema a crescer, "só que", surpresa no fim.
3. Voz: a pessoa grava. Sem gravação, `voz_chatterbox.py` (grátis, voz real do Cadu com emoção; instruções no topo). O `voz_neural.py` (Piper, Kokoro) serve só para rascunho: soou robótico, mesmo com o tom ajustado à mão. Não use o espeak. Exemplo de tempos em `historias/cacareco/falas.tsv`; faixa pronta em `historias/cacareco/som/voz-cadu.m4a` (serve no comando `voz`).
4. `historia.sh voz` dá o quadro de cada palavra e o `NQ`. Câmera, expressão e efeito marcam-se por esses quadros. Voz nova muda os tempos: refaça as marcas.
5. `prova` com 3 a 6 quadros por cena, incluindo o quadro de cada troca. Um agente crítico, no máximo duas rodadas.
6. `medir`, `som`, `rascunho`; só depois `final`.

## Voz do Cadu: escolher tomadas

- Gere 5 a 9 tomadas por fala e só aceite as que a transcrição entende por completo. Repita a prova **depois de montar, com a música**: esticar 1 a 2% já estragou "encheu as urnas" e "numa rinoceronte".
- `medir_voz.py` dá a semelhança com o Cadu real e o tom do fim de cada tomada. Primeiro clareza, depois semelhança.
- Prefira a tomada que cabe no tempo sem acelerar.
- Só clone vozes doadas (como a do Cadu) ou com autorização de quem fala.

## Pergunta na abertura

- Texto só com `?`. Com `...` ou `?!` a voz faz pausa e cai no fim: soa a exclamação.
- Gere umas 20 tomadas e escolha com `medir_voz.py` uma que **suba no fim** (+5 meios-tons ou mais). Um "?" na transcrição não prova nada.
- Ênfase: alongar a palavra 12% e subir 2,5 dB. Não acentue a primeira sílaba.
- A cena é uma história à parte (`historias/cacareco-abertura`): `QR` é o quadro em que começa a palavra forte, e tudo se marca a partir dele. Mude `QR` e `NQ` quando a voz mudar.
- Juntar sem renderizar o filme outra vez: `ffmpeg -f concat` com `-c:v copy` nos dois mp4; o som refaz-se a partir dos dois `som/mix.wav`, com a abertura cortada em NQ/30 s. Espere o render acabar antes de juntar.

## Identidade do canal

- Nome: **Brasil, Nem Te Conto**. Lema: "Histórias reais que parecem mentira".
- Mascote: o contador de histórias de chapéu de palha (`personagem("pal")`, cara `susto`). Cores: verde #009C3B, amarelo #FFD21E, azul #2447C8, contorno `TR`.
- `canal/retrato.sh` faz a foto (`canal/retrato.cpp`, 1600 x 1600, corte redondo). `canal/banner.sh` faz o banner (`canal/banner.cpp`, 2560 x 1440, JPG até 6 MB; o essencial nos 1546 x 423 do centro).
- Nada de fundo liso, raios e cabeças soltas: o autor achou que parecia feito por IA. Arte do canal é uma cena 3D iluminada, com objetos e letras físicas, sombras e desfoque.
- Título do short: a pergunta, com a palavra absurda em maiúsculas. Descrição: facto e ano, desfecho, pergunta ao público, convite a inscrever-se, aviso de voz por IA, hashtags. Português do Brasil.

## Biblioteca

- `biblioteca/bandeira.hpp`: `bandeira(m, centro, largura)`, bandeira do Brasil 3D para a parede. Não ponha balões nem o ator à frente dela.

- `biblioteca/rino.hpp`: a rinoceronte (anda, pula, fala, pisca, faixa, coroa de flores). Molde para outros bichos de quatro patas: troque os contornos `corpo` e `cab`.
- Em `historias/cacareco`: `cidade`, `palanque`, `sala`, `urna` e `mesa_` (`lugares.hpp`); `cedula`, `placa` e `carimbo` (`personagens.hpp`).

## Correções que já custaram uma prova

- Título na tela com letreiro 3D na cena: ponha o título em y perto de 290, acima da placa.
- `titulo` some nos últimos 6 quadros: acabe-o 6 quadros depois da palavra importante.
- `palco3` nasce centrado na origem, com a borda em y = ±metade do fundo: ator em cima dele fica perto de y = 0,6.
- Plateia à frente da lente: só nos lados (|x| > 1,6). `turma` retira quem tapa; atores soltos, não.
- Objeto espalhado numa mesa: some a meia largura do objeto antes de escolher o intervalo.
- Placa que a narração cita tem de estar inteira e em foco (`fo`) nesse quadro.

## Trocar só a voz

Se cada fala começar no mesmo tempo da antiga, as imagens servem: `voz`, `som` e `final` refazem apenas som e legenda, em poucos minutos, desde que `_obra/final` ainda exista e nenhum `.hpp`/`.cpp` tenha mudado.

## Linux

O motor original não compilava com GCC 13. A cópia deste repositório tem a correção em `cpp/raio.hpp`: `push_back({})` virou `push_back(No4{})`.
