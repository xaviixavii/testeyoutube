---
name: historias-brasil
description: Faz shorts verticais de histórias reais e absurdas do Brasil, no visual da Cacareco (boneco 2D em mundo 3D, por código em C++). Use quando pedirem uma nova história para o canal "Brasil, Nem Te Conto", mudar a da Cacareco, trocar ou melhorar a voz, pôr uma pergunta na abertura, fazer título, descrição, foto de perfil ou banner do canal, ou renderizar o vídeo final.
---

# Histórias do Brasil

O motor é a skill `rickclips-style-cpp` (pasta ao lado, licença em `LICENSE`: uso livre em vídeos, não pode ser vendida). Leia o SKILL.md dela para os comandos. O exemplo completo está em `historias/cacareco`.

## Fluxo

Duração pedida pelo dono do canal: **45 a 60 segundos** (cerca de 145 a 155 palavras com o Cadu). A história pode ser de fora do Brasil; nesse caso, avisar.

1. História: fonte dupla para cada facto, guardada em `fontes.md`. O que não confirmar, corte.
2. Roteiro até 90 palavras: absurdo na primeira frase, de preferência com "você" dentro da história, segunda surpresa aos 5-10 s, problema a crescer, "só que", surpresa no fim.
3. Voz: a pessoa grava. Sem gravação, `voz_chatterbox.py` (grátis, voz real do Cadu com emoção; instruções no topo). O `voz_neural.py` (Piper, Kokoro) serve só para rascunho: soou robótico, mesmo com o tom ajustado à mão. Não use o espeak. Exemplo de tempos em `historias/cacareco/falas.tsv`; faixa pronta em `historias/cacareco/som/voz-cadu.m4a` (serve no comando `voz`).
4. `historia.sh voz` dá o quadro de cada palavra e o `NQ`. Câmera, expressão e efeito marcam-se por esses quadros. Voz nova muda os tempos: refaça as marcas.
5. `prova` com 3 a 6 quadros por cena, incluindo o quadro de cada troca. Um agente crítico, no máximo duas rodadas.
6. `medir`, `som`, `rascunho`; só depois `final`.

## Prender nos primeiros segundos

Tirado dos shorts mais vistos do género (vistas e capas públicas) e dos números do próprio canal. São pistas, não garantias. Exemplo completo: `historias/voo375`.

- Quadro 0: um objeto absurdo e uma cara, já em movimento. Nada de paisagem nem de logótipo.
- A coisa impossível acontece antes de 1,5 s. Lugar e ano nunca numa frase ou letreiro só deles antes dos 12 s: foi aí que o público mais saiu (ver `canal/estatisticas.md` na raiz do repositório, ler antes de cada roteiro).
- Segunda frase curta que abre uma pergunta ("E foi de propósito."), respondida só perto do fim.
- Cenário novo a cada 2 a 4 s; na mesma cena, um acontecimento novo a cada 1,5 s.
- Fala perto de 2,5 a 3 palavras por segundo, com silêncios de dentro cortados a 0,13 s.
- Um golpe tardio (aqui, o agradecimento 35 anos depois) e última frase que emenda na primeira, com `NQ` poucos quadros depois da última palavra.
- **Final em anel** (exemplo: `historias/danca`): o fim não se nota porque o último quadro é o anterior ao quadro 0. A última fala é uma frase por acabar que a primeira completa ("Só se sabe que, de repente, no meio da rua," → "esta mulher começou a dançar"); gerar as duas numa só tomada e cortar na vírgula. A cena A começa em quadros negativos (`LO`), e `anel.sh final` copia-os para o fim do filme. `anel.sh som` dobra a cauda da mistura sobre o começo. Nada de tremor de câmera (`treme`) nem pancada forte no quadro 0, piscada no quadro 0 ou título que entra no zero: tudo começa antes.
- Escolha do tema: veja as vistas de vários vídeos sobre a mesma história. Um recorde antigo com dezenas de cópias paradas é tema gasto; vários êxitos recentes é procura viva.
- Morte real: não a esconda. Se não couber na narração, a frase não pode mentir ("todos os **passageiros**") e a descrição conta.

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
- **Em cada vídeo entregue**, escrever no próprio chat o título, a descrição completa e o comentário para fixar (não só apontar para `publicar.md`).
- **Usar sempre as skills `yt-*`** (pacote [youtube-agent-skill](https://github.com/Jakeschincariol/youtube-agent-skill), MIT), com a voz de `canal/voz.md`: `yt-viral` para escolher o tema; `yt-script` para escrever 5 ganchos, pontuar e ficar com o melhor antes de gravar a voz; `yt-package` para 10 títulos; `yt-seo` para a descrição, tags e pesquisas; `yt-comment` para o comentário a fixar.
- `hookscore.py` só reconhece palavras inglesas: pontuar a tradução inglesa do gancho e tratar a nota como indício. `title.py` serve em português para tamanho, maiúsculas, números e repetição; as palavras vagas ele só conhece em inglês.

## Biblioteca

- `biblioteca/bandeira.hpp`: `bandeira(m, centro, largura)`, bandeira do Brasil 3D para a parede. Não ponha balões nem o ator à frente dela.

- `biblioteca/rino.hpp`: a rinoceronte (anda, pula, fala, pisca, faixa, coroa de flores). Molde para outros bichos de quatro patas: troque os contornos `corpo` e `cab`.
- Em `historias/cacareco`: `cidade`, `palanque`, `sala`, `urna` e `mesa_` (`lugares.hpp`); `cedula`, `placa` e `carimbo` (`personagens.hpp`).

- Em `historias/voo375`: `aviao` (`aviao.hpp`, com caras nas janelas, rodas e volta completa), `ceu_aberto`, cabine de passageiros e do piloto, Palácio do Planalto, pista, gabinete (`lugares.hpp`), `quepe3`.
- Em `historias/danca` (praga da dança, 1518): praça medieval com casas enxaimel e catedral (`praca`, 3 horas do dia), palco com faixa, sala de médicos, santuário, carroça que anda e sapatos em 3D (`sapato3`) em `lugares.hpp`; `dancando(...)`, que gera a dança de qualquer boneco no compasso, e multidão de 400 em `personagens.hpp`
- Em `historias/mascaras` (máscaras de chumbo, 1966, final em anel): `morro(m, DIA|TARDE|NOITE)` com Niterói, a baía e o Pão de Açúcar ao fundo, `mascara3`, bilhete que se escreve sozinho (`tinta_mao`), `onibus` com letreiro que troca, oficina de rádios e TVs, loja, bar com relógio, delegacia e luz no céu em `lugares.hpp`; roupa `capa` e máscara no rosto que segue a cabeça (`mascarado`) em `personagens.hpp`
- Em `historias/cesio` (césio-137, 1987, final em anel): `po` e `capsula` que brilham, sala dia/noite com janela, velas que se apagam, clínica em ruínas com `maquina`, ferro-velho com `sucata` e `carrinho`, `lugar_J` (ônibus por dentro), estádio, casa demolida com escavadeira e cidade ao amanhecer em `lugares.hpp`; `tua_mao` (a mão de quem vê, para abrir na 2.ª pessoa), `detector`, `saco2`, `enjoo` em `personagens.hpp`; contador Geiger em `som.hpp`
- Em `historias/corposeco-longo`: vila colonial, trilha na mata, placas de cidades, jabuticabeira, rio com placa, deserto, sala de aula com quadro, fogueira, gruta, chuva e jornal em `base.hpp`; Unhudo, Pedro com o balaio e vara de marmelo
- Em `historias/corposeco` (lenda do Corpo-Seco, final em anel): `seca` (árvore morta com raízes), `cemiterio` com `cova` aberta ou tapada (dia, tarde, noite), céu com portão, inferno com `fogo`, caminhão dos bombeiros, `caverna`, serra com placa em `lugares.hpp`; o monstro de casca `seco` (olhos e boca de 0 a 1), `abraco` (dois braços que fecham sobre a lente), `tua_mao` que seca, `torroes` em `personagens.hpp`. Lenda conta-se com "diz a lenda", "contam", "dizem", e a descrição diz que é folclore
- Em `historias/pisadeira` (lenda da Pisadeira, final em anel): casa em corte com telhado e buraco (`quarto`, `telhado`), rua colonial mineira de dia (`casarao`, `igreja`), cozinha com fogão a lenha (`cozinha`), laboratório do sono, cabana de troncos e quarto japonês em `lugares.hpp`; `dorme(...)` (pessoa deitada de lado para a lente, com colcha que afunda), `cara_velha`, `unhas`, `cabelo_bravo` e `pezao` em `personagens.hpp`; passos em telha (`telha_`) e respiração (`sopro_`) em `som.hpp`
- Em `historias/mula` (Mula sem Cabeça, final em anel): `Mula` de perfil ou de frente que galopa, empina, chora e perde o freio, com `labareda` no pescoço e `freio` que se arranca (`mula.hpp`); perseguição de frente para a câmera, boneco de bruços (`brucos`), `gola_padre`, raio e rua com igreja (`plano.hpp`); galope, choro e labareda em `som.hpp`. **Molde para o próximo em anel:** `gera_tempos.py` lê o roteiro e as palavras alinhadas, e as cenas marcam-se por `I(frase)` e `w(frase, palavra)`: voz nova já não obriga a refazer as marcas
- Em `historias/mapinguari` (Mapinguari, final em anel): mata amazônica de dia ou de noite (`selva`, com largura do caminho) e clareira com casa (`clareira`); `Mapi`, gigante peludo de um olho com boca na barriga (também serve de preguiça gigante), pelo que mexe (`pelo_`), `ondas` de grito, `fedor`, `tonto`, `mira_`, `balao_` e `arma`; grito, rugido e passo molhado em `som.hpp`. Passagens na vertical só existem com `viga` e `tijolo`. Close num boneco: câmera quase nivelada, porque a escala vem da profundidade do pé
- Em `historias/baile` (Baile dos Mortos, final em anel): `salao(m, vivo, min_, lustres)` com lustres, janelões e relógio que anda (festa viva ou morta), `valsa(Q, q, Roda)` que põe pares a dançar, a parar e a encarar a câmera, `Dama` que vira caveira (`morto`, `olho`, `boca`) e estende a `palma`, `Cavalo` de frente com cavaleiro, `campo`, `casagrande` e `ruina` que trocam de lugar na névoa, em `baile.hpp`; valsa empenada, badaladas e sussurro em `som.hpp`. Depois de montar a voz, correr `historia.sh voz` antes do som: sem `voz.wav` a mistura sai muda.
- Em `historias/mula-longo` (Mula sem Cabeça, horizontal, 4 minutos e pouco): casebre com vela que se apaga, fachada com porta que abre, capela com bancos, encruzilhada, palácio, jardim e quarto de rei com cama de dossel (`lugares.hpp`); rainha e rei com `coroa`, padre sem cabeça a cavalo (`SemCabeca`), mão que vira casco, trouxa de pano, pegadas em brasa, agulha e gota, rédea que se puxa (`desenhos.hpp`). História inteira na 2.ª pessoa. **Molde para o próximo comprido.** Com a mula no ecrã, o letreiro vai para o lado livre da chama (x perto de 440 ou 1480), nunca ao centro.

## Correções que já custaram uma prova

- Música: use uma só `M.musica(15, 0)` e some a batida de início. Cada chamada guarda faixas do filme inteiro; 35 chamadas esgotaram a memória.
- Duas vozes Chatterbox em paralelo não cabem em 15 GB: uma só, com 4 núcleos, e nenhuma prova ao mesmo tempo.
- `poeira` nasce com bolas de até 0,9 m: tapa o ator. Use `Po().r({.08, .30})` e desenhe-a antes dele.
- `.pisca(false)` no ator do quadro 0: ele piscava logo na capa do vídeo.
- Mundo de cabeça para baixo: a rotação da câmera é o 5.º valor da `Chave`, em graus. O boneco só roda junto com `.tombo(1e6)` **e** `.box({-5, 5, -5, 5})`; sem a caixa, as cabeças são cortadas. Câmera abaixo do chão: `.chao = -999`.
- `E(fora, frente, cima)` com três números: `fora` positivo é para fora nos dois braços. Negativo cruza o braço no peito.
- `olhar` para um ponto muito ao lado vira a cabeça e o cabelo tapa a cara. Deixe `nullptr` e use `vira` e `Cara(...).g(x, y)`.
- Quepe com câmera baixa tapa os olhos: baixe a cara com `s(.07)`.
- Nome estrangeiro que a transcrição não entende ("Boeing"): troque a palavra, não insista em tomadas.

- Título na tela com letreiro 3D na cena: ponha o título em y perto de 290, acima da placa.
- `titulo` some nos últimos 6 quadros: acabe-o 6 quadros depois da palavra importante.
- `palco3` nasce centrado na origem, com a borda em y = ±metade do fundo: ator em cima dele fica perto de y = 0,6.
- Plateia à frente da lente: só nos lados (|x| > 1,6). `turma` retira quem tapa; atores soltos, não.
- Objeto espalhado numa mesa: some a meia largura do objeto antes de escolher o intervalo.
- Placa que a narração cita tem de estar inteira e em foco (`fo`) nesse quadro.

## Vídeo comprido, na horizontal (4 a 8 minutos)

Só quando o dono do canal pedir um vídeo longo; o normal são shorts. Exemplo completo: `historias/corposeco-longo`.

- `motor_horizontal.sh DEST` copia o motor para DEST em 1920 x 1080. Depois usa-se `DEST/historia.sh` como o normal. Título ao centro em `V2{960, 160}`.
- `CENARIO=.667 SALTA=1 DEST/historia.sh final PASTA` faz o cenário a 2/3 e um quadro sim, outro não: cerca de 2 s por quadro em vez de 6, quase sem diferença à vista.
- `gera_tempos.py` escreve `tempos.hpp` com `I(fala)`, `w(fala, palavra)` e `f(fala)`. Sem voz, estima os tempos: dá para fazer e provar todas as cenas antes de a voz existir.
- `cena(a, b, tons, sol, camera, mundo, desenho, extra)` em `base.hpp` cria a cena e a troca num só lugar. A câmera vai de 0 a 1, por isso a voz nova não obriga a refazer nada.
- Provas em paralelo: uma pasta por processo, senão apagam os quadros umas das outras.
- Texto por volta de 900 palavras, 1 cena a cada 4 a 5 s, e no fim 9 s sem fala para o ecrã final do YouTube.
- Título com câmera: aponte para z perto de 1,3 a 1,6, para o chapéu não ficar debaixo das letras.
- `capa/` faz a miniatura com um quadro do próprio filme.

## Short mais rápido

`motor_vertical.sh DEST` faz uma cópia do motor em 1080 x 1920 com o cenário leve e as acelerações de `motor_rapido.py`. Depois: `MOTOR=DEST CENARIO=.667 SALTA=1 historias/mapinguari/anel.sh final` (o `anel.sh` a copiar é esse: renderiza o anel e codifica uma só vez). Provas e `medir` também correm em `DEST/historia.sh`.

O que demorava, medido em quadros da Mula (4 núcleos): mata 3,67 → cerca de 1,7 s por quadro; rua 1,84 → cerca de 0,95. Imagem igual: diferença média abaixo de 0,03 em 255. Filme inteiro: o Mapinguari (1402 quadros, quase todo na mata) levou 65 min; a Mula, no motor antigo, cerca de 108.

- A árvore de triângulos saía mal dividida por causa de uma caixa vazia. Corrigir uma linha foi o maior ganho. Uma árvore única de 8 lados foi testada e não ganhou nada a mais.
- Mais processos ao mesmo tempo não ajudam: os núcleos já vão a 90%. Gerar voz durante o render atrasa os dois.

## Trocar só a voz

Se cada fala começar no mesmo tempo da antiga, as imagens servem: `voz`, `som` e `final` refazem apenas som e legenda, em poucos minutos, desde que `_obra/final` ainda exista e nenhum `.hpp`/`.cpp` tenha mudado.

## Linux

O motor original não compilava com GCC 13. A cópia deste repositório tem a correção em `cpp/raio.hpp`: `push_back({})` virou `push_back(No4{})`.
