#!/usr/bin/env bash
# canal/banner.sh [LARGURA] [RAIOS] [SAIDA] : 2560 8 canal/banner.jpg por omissao (JPG: o YouTube so aceita ate 6 MB). Usa uma copia do motor com a imagem deitada (16:9).
set -e; cd "$(dirname "$0")/.."; export SKILL="$PWD/.claude/skills/rickclips-style-cpp"; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cp "$SKILL"/cpp/*.hpp "$T"; sed -i 's|c\.f \* y / k + 960|c.f * y / k + 303.75|' "$T/camera.hpp"; sed -i 's|1920 \* esc|607.5 * esc|; s|/ esc - 960|/ esc - 303.75|' "$T/foto.hpp"; sed -i 's|- 960)|- 303.75)|g' "$T/compoe.hpp"
g++ -std=c++20 -O3 -ffp-contract=fast -fno-math-errno -pthread -I "$T" canal/banner.cpp -o "$T/b"; "$T/b" "$T/cru.png" "${1:-2560}" "${2:-8}"
ffmpeg -v error -y -i "$T/cru.png" -vf "eq=saturation=.86,noise=alls=5:allf=u,format=yuvj444p" -q:v 2 -frames:v 1 "${3:-canal/banner.jpg}"
