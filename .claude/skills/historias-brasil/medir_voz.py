#!/usr/bin/env python3
"""Mede tomadas de voz: semelhança com o Cadu real e se a frase sobe no fim (pergunta) ou desce (afirmação).

Uso: medir_voz.py PASTA_DO_MODELO TOMADA.wav [...]     (mesmo ambiente do voz_chatterbox.py, sem mais nada a instalar)
Semelhança: as gravações reais, comparadas entre si, dão 0,91; abaixo de 0,85 já se nota. Frases de 1 s dão sempre menos.
Fim: meios-tons do ponto mais alto dos últimos 0,2 s com voz, face à mediana da frase. Pergunta boa: +5 ou mais.
"""
import sys
from pathlib import Path

import librosa
import numpy as np
import torch
from chatterbox.models.voice_encoder import VoiceEncoder

ve = VoiceEncoder()
ve.load_state_dict(torch.load(Path(sys.argv[1]) / "ve.pt", weights_only=True))
ve.eval()


def le(f):
    return librosa.effects.trim(librosa.load(f, sr=16000)[0], top_db=35)[0]


def marca(x):
    e = np.asarray(ve.embeds_from_wavs([x], sample_rate=16000)).reshape(-1, 256).mean(0)
    return e / np.linalg.norm(e)


ref = marca(le(Path(__file__).parent / "biblioteca/cadu-referencia.flac"))
for f in sys.argv[2:]:
    x = le(f)
    f0, voz, _ = librosa.pyin(x, fmin=65, fmax=420, sr=16000, hop_length=160)
    f0 = f0[voz & ~np.isnan(f0)]
    fim = 12 * np.log2(np.percentile(f0[-20:], 90) / np.median(f0)) if len(f0) > 20 else float("nan")
    print(f"{f}  {len(x) / 16000:.2f} s  semelhança {marca(x) @ ref:.2f}  fim {fim:+.1f} meios-tons", flush=True)
