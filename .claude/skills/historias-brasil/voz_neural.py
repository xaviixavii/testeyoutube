#!/usr/bin/env python3
"""Voz-guia neural em português do Brasil (sem gravação e sem crédito).

Uso: voz_neural.py VOZ FALAS.tsv SAIDA.wav [PASTA_DOS_MODELOS]
VOZ: alex, dora, santa (Kokoro, Apache 2.0) ou cadu, faber (Piper, dados CC0).
FALAS.tsv: inicio <tab> limite do fim <tab> texto (segundos; números por extenso).
Cada fala começa no seu tempo e ajusta a velocidade (0,90 a 1,18) para caber.

Instalar: pip install "sherpa-onnx<2" soundfile numpy   (a 2.x não traz o conversor de texto para fonemas)
Modelos, em github.com/k2-fsa/sherpa-onnx/releases/tag/tts-models, extraídos na PASTA_DOS_MODELOS:
  kokoro-multi-lang-v1_0.tar.bz2, vits-piper-pt_BR-cadu-medium.tar.bz2, vits-piper-pt_BR-faber-medium.tar.bz2
"""
import sys
from pathlib import Path

import numpy as np
import sherpa_onnx as so
import soundfile as sf

KOKORO = {"dora": 42, "alex": 43, "santa": 44}


def motor(voz, base):
    if voz in KOKORO:
        d = base / "kokoro-multi-lang-v1_0"
        m = so.OfflineTtsModelConfig(num_threads=2, kokoro=so.OfflineTtsKokoroModelConfig(
            model=str(d / "model.onnx"), voices=str(d / "voices.bin"), tokens=str(d / "tokens.txt"),
            data_dir=str(d / "espeak-ng-data"), lang="pt-br"))
    else:
        d = base / f"vits-piper-pt_BR-{voz}-medium"
        m = so.OfflineTtsModelConfig(num_threads=2, vits=so.OfflineTtsVitsModelConfig(
            model=str(d / f"pt_BR-{voz}-medium.onnx"), tokens=str(d / "tokens.txt"), data_dir=str(d / "espeak-ng-data"),
            noise_scale=.9, noise_scale_w=1.0))  # entoação mais solta que o padrão (.667, .8)
    return so.OfflineTts(so.OfflineTtsConfig(model=m)), KOKORO.get(voz, 0)


def main():
    voz, falas, saida = sys.argv[1], Path(sys.argv[2]), sys.argv[3]
    tts, sid = motor(voz, Path(sys.argv[4] if len(sys.argv) > 4 else "."))
    sr = tts.sample_rate

    def gera(texto, vel):
        x = np.array(tts.generate(texto, sid=sid, speed=vel).samples)
        som = np.where(abs(x) > .012)[0]
        if not len(som):
            sys.exit(f"a voz saiu muda em: {texto}")
        x = x[max(0, som[0] - int(.02 * sr)):som[-1] + int(.06 * sr)].copy()
        k = int(.008 * sr)
        x[:k] *= np.linspace(0, 1, k)
        x[-3 * k:] *= np.linspace(1, 0, 3 * k)
        return x

    linhas = [l.split("\t") for l in falas.read_text(encoding="utf-8").splitlines() if l.strip()]
    y = np.zeros(int((float(linhas[-1][1]) + 2) * sr))
    fim = 0
    for a, b, texto in linhas:
        a, b, vel = float(a), float(b), 1.0
        x = gera(texto, vel)
        for _ in range(3):
            r = len(x) / sr / (b - a)
            if .93 <= r <= 1:
                break
            nova = min(1.18, max(.90, vel * r * 1.02))
            if abs(nova - vel) < .01:
                break
            vel, x = nova, gera(texto, nova)
        x *= .09 / np.sqrt((x ** 2).mean())
        i = int(a * sr)
        y[i:i + len(x)] += x
        fim = max(fim, i + len(x))
        t = a + len(x) / sr
        print(f"{a:6.2f}-{t:6.2f}  vel {vel:.2f}  {'PASSOU DO LIMITE  ' if t > b + .05 else ''}{texto}")
    y = y[:fim]
    sf.write(saida, y * .8 / max(.8, abs(y).max()), sr)


main()
