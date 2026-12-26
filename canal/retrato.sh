#!/usr/bin/env bash
# canal/retrato.sh [LARGURA] [RAIOS] [SAIDA] : 1600 8 canal/foto-de-perfil-3.jpg por omissao. Usa uma copia do motor com a imagem quadrada.
set -e; cd "$(dirname "$0")/.."; export SKILL="$PWD/.claude/skills/rickclips-style-cpp"; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cp "$SKILL"/cpp/*.hpp "$T"; sed -i 's|c\.f \* y / k + 960|c.f * y / k + 540|' "$T/camera.hpp"; sed -i 's|1920 \* esc|1080 * esc|; s|/ esc - 960|/ esc - 540|' "$T/foto.hpp"; sed -i 's|- 960)|- 540)|g' "$T/compoe.hpp"
g++ -std=c++20 -O3 -ffp-contract=fast -fno-math-errno -pthread -I "$T" canal/retrato.cpp -o "$T/b"; "$T/b" "$T/cru.png" "${1:-1600}" "${2:-8}"
ffmpeg -v error -y -i "$T/cru.png" -vf "eq=saturation=.86,noise=alls=5:allf=u,format=yuvj444p" -q:v 2 -frames:v 1 "${3:-canal/foto-de-perfil-3.jpg}"
