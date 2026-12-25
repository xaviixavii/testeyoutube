#!/usr/bin/env python3
"""Narração expressiva com o Chatterbox multilingue (licença MIT) na voz real do Cadu (gravações CC0 da OHF-Voice).

Uso: voz_chatterbox.py FALAS.tsv PASTA_DE_SAIDA [PASTA_DO_MODELO]
Gera 4 tomadas por fala (NN_T.wav). Em 4 núcleos, sem GPU: cerca de 25 s por tomada.
Depois: transcrever, ficar com a mais fiel ao texto que caiba no tempo, cortar silêncios e acelerar no máximo uns 6%.

Instalar (Python 3.11): pip install chatterbox-tts "setuptools<81"
Modelo, de huggingface.co/ResembleAI/chatterbox (descarregar um a um, em paralelo dá erro 429): ve.pt, s3gen.pt,
t3_mtl23ls_v2.safetensors, grapheme_mtl_merged_expanded_v1.json, conds.pt, Cangjie5_TC.json
O áudio leva uma marca de água inaudível (Perth), posta pelo próprio Chatterbox.
"""
import sys
from pathlib import Path

import soundfile as sf
import torch
from chatterbox.mtl_tts import ChatterboxMultilingualTTS

REF = Path(__file__).parent / "biblioteca/cadu-referencia.flac"
TOMADAS = [(.65, .5), (.5, .5), (.8, .5), (.65, .4)]  # (emoção, fidelidade ao ritmo da referência)

falas, saida = Path(sys.argv[1]), Path(sys.argv[2])
saida.mkdir(parents=True, exist_ok=True)
modelo = ChatterboxMultilingualTTS.from_local(sys.argv[3] if len(sys.argv) > 3 else "modelo", "cpu")
for t, (emocao, cfg) in enumerate(TOMADAS):
    for i, linha in enumerate(l for l in falas.read_text(encoding="utf-8").splitlines() if l.strip()):
        f = saida / f"{i:02d}_{t}.wav"
        if f.exists():
            continue
        torch.manual_seed(100 + 17 * t + i)
        w = modelo.generate(linha.split("\t")[2], language_id="pt", audio_prompt_path=str(REF), exaggeration=emocao, cfg_weight=cfg)
        sf.write(f, w.squeeze().numpy(), modelo.sr)
        print(f, flush=True)
