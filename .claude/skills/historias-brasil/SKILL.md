---
name: historias-brasil
description: Faz shorts verticais de histórias reais e absurdas do Brasil, no visual da Cacareco (boneco 2D em mundo 3D, por código em C++). Use quando pedirem uma nova história para o canal, mudar a da Cacareco, trocar a voz-guia por uma gravação ou renderizar o vídeo final.
---

# Histórias do Brasil

O motor é a skill `rickclips-style-cpp` (pasta ao lado, licença em `LICENSE`: uso livre em vídeos, não pode ser vendida). Leia o SKILL.md dela para os comandos. O exemplo completo está em `historias/cacareco`.

## Fluxo

1. História: fonte dupla para cada facto, guardada em `fontes.md`. O que não confirmar, corte.
2. Roteiro até 90 palavras: absurdo na primeira frase, lugar e ano, problema a crescer, "só que", surpresa no fim.
3. Voz: a pessoa grava. Sem gravação, voz neural: `voz_neural.py alex falas.tsv som/voz-guia.wav` (instruções no topo do ficheiro; exemplo em `historias/cacareco/falas.tsv`). Não use o espeak: a voz robótica foi rejeitada. Voz escolhida para a Cacareco: `cadu`. Para soar menos robótica: 5 a 9 tomadas por frase, ficar com a mais clara e de entoação mais variada, velocidade entre 0,92 e 1,15, um pouco de graves e de sala no fim. Interpretação pedida: emocionante e chique. Faz-se depois da síntese, com o Praat (`praat-parselmouth`, Manipulation): tom de base 100 a 126 Hz conforme a frase, variação de tom x1,5, e nas palavras-chave +1,5 a +3 semitons, até 12% mais longas e +2 dB (frases solenes descem em vez de subir). A faixa pronta está em `historias/cacareco/som/voz-cadu.m4a` (serve no comando `voz`).
4. `historia.sh voz` dá o quadro de cada palavra e o `NQ`. Câmera, expressão e efeito marcam-se por esses quadros. Voz nova muda os tempos: refaça as marcas.
5. `prova` com 3 a 6 quadros por cena, incluindo o quadro de cada troca. Um agente crítico, no máximo duas rodadas.
6. `medir`, `som`, `rascunho`; só depois `final`.

## Biblioteca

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
