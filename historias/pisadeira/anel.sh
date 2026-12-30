#!/bin/sh
# anel.sh som    mistura em anel: o que ainda soa depois do ultimo quadro continua por cima do comeco
# anel.sh final  render em anel: o fim do filme (P) sao os quadros da cena A antes do zero. Rodar de historias/
set -e
D=$(cd "$(dirname "$0")" && pwd); cd "$D/.."; H=../.claude/skills/rickclips-style-cpp/historia.sh; NQ=$(sed -n 's/.*[ ,]NQ = \([0-9]*\).*/\1/p' pisadeira/tempos.hpp | head -1)
case "$1" in
  som) CAUDA=60 $H som pisadeira; python3 - pisadeira/som/mix.wav "$NQ" <<'P'
import sys, wave
import numpy as np
f, nq = sys.argv[1], int(sys.argv[2]); w = wave.open(f); sr, n = w.getframerate(), w.getnframes(); b = np.frombuffer(w.readframes(n), np.uint8).reshape(n, 2, 3); w.close()
x = ((b[..., 0].astype(np.int32) << 8 | b[..., 1].astype(np.int32) << 16 | b[..., 2].astype(np.int32) << 24) >> 8) / 8388608.0
N = nq * sr // 30; y = x[:N].copy(); c = x[N:]; y[:len(c)] += c * np.linspace(1, 0, len(c))[:, None] ** .5; p = np.abs(y).max(); print("pico %.3f, salto na emenda %.4f" % (p, np.abs(y[0] - y[-1]).max())); y *= min(1, .84 / p)
v = np.round(y * 8388607).astype(np.int32); o = np.stack([v & 255, v >> 8 & 255, v >> 16 & 255], -1).astype(np.uint8); w = wave.open(f, "wb"); w.setnchannels(2); w.setsampwidth(3); w.setframerate(sr); w.writeframes(o.tobytes()); w.close()
P
  ;;
  final) O=pisadeira/_obra/final; $H final pisadeira --so A --saida pisadeira/_obra/lixo.mp4; rm -rf $O/P; mkdir $O/P; python3 - $O "$NQ" <<'P'
import glob, os, re, shutil, sys
o, nq = sys.argv[1], int(sys.argv[2])
for f in glob.glob(o + "/A/q-*.jpg"): shutil.copy(f, "%s/P/q%04d.jpg" % (o, nq + int(re.search(r"q(-\d+)", f).group(1))))
for f in glob.glob(o + "/*/*.jpg"): os.utime(f)
P
  $H final pisadeira;;
esac
