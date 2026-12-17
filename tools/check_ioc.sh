#!/usr/bin/env bash
# auto-mobile.ioc를 임시 폴더에서 CubeMX로 다시 생성해 레포의 생성 코드와 같은지 비교한다.
# 다르면 .ioc만 고치고 재생성을 안 했거나, USER CODE 구역 밖을 손으로 고친 것이다.
#   bash tools/check_ioc.sh
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
MX="${CUBEMX:-/Applications/STMicroelectronics/STM32CubeMX.app/Contents/MacOs/STM32CubeMX}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/auto-mobile"
cp "$ROOT/auto-mobile.ioc" "$TMP/auto-mobile/"
# USER CODE 구역은 CubeMX가 기존 파일에서 보존하므로 레포의 Core를 먼저 복사해 둔다
cp -R "$ROOT/Core" "$TMP/auto-mobile/"

printf 'config load %s\nproject generate\nexit\n' "$TMP/auto-mobile/auto-mobile.ioc" > "$TMP/gen.txt"
"$MX" -q "$TMP/gen.txt" > "$TMP/mx.log" 2>&1 || true
if [ "$(grep -cE '^OK$' "$TMP/mx.log")" -lt 2 ]; then
  echo "CubeMX 생성 실패:"; grep -E "^(OK|KO)|ERROR" "$TMP/mx.log" | tail -20; exit 1
fi

fail=0
for p in Core Drivers STM32F446RETX_FLASH.ld STM32F446RETX_RAM.ld; do
  diff -r -x AGENTS.md -x CLAUDE.md "$ROOT/$p" "$TMP/auto-mobile/$p" > "$TMP/diff.txt" || { echo "다름: $p"; head -40 "$TMP/diff.txt"; fail=1; }
done
[ $fail -eq 0 ] && echo "IOC OK: 레포 생성 코드 = auto-mobile.ioc 재생성 결과"
exit $fail
