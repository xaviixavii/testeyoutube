#!/bin/sh
# anel.sh som    mistura em anel: o que ainda soa depois do ultimo quadro continua por cima do comeco
# anel.sh final  render em anel, numa so passagem: com ANEL=NQ o motor copia para P (o fim do filme) os quadros da cena A antes do zero
# MOTOR = pasta feita por historias-brasil/motor_vertical.sh
set -e
D=$(cd "$(dirname "$0")" && pwd); N=$(basename "$D"); cd "$D/.."; H=${MOTOR:?diga a pasta do motor vertical}/historia.sh; NQ=$(sed -n 's/.*[ ,]NQ = \([0-9]*\).*/\1/p' $N/tempos.hpp | head -1)
case "$1" in
  som) CAUDA=60 $H som $N; python3 - $N/som/mix.wav "$NQ" <<'P'
import sys, wave
import numpy as np
f, nq = sys.argv[1], int(sys.argv[2]); w = wave.open(f); sr, n = w.getframerate(), w.getnframes(); b = np.frombuffer(w.readframes(n), np.uint8).reshape(n, 2, 3); w.close()
x = ((b[..., 0].astype(np.int32) << 8 | b[..., 1].astype(np.int32) << 16 | b[..., 2].astype(np.int32) << 24) >> 8) / 8388608.0
N = nq * sr // 30; y = x[:N].copy(); c = x[N:]; y[:len(c)] += c * np.linspace(1, 0, len(c))[:, None] ** .5; p = np.abs(y).max(); print("pico %.3f, salto na emenda %.4f" % (p, np.abs(y[0] - y[-1]).max())); y *= min(1, .84 / p)
v = np.round(y * 8388607).astype(np.int32); o = np.stack([v & 255, v >> 8 & 255, v >> 16 & 255], -1).astype(np.uint8); w = wave.open(f, "wb"); w.setnchannels(2); w.setsampwidth(3); w.setframerate(sr); w.writeframes(o.tobytes()); w.close()
P
  ;;
  final) rm -rf $N/_obra/final/P; ANEL=$NQ $H final $N;;
esac
