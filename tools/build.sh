#!/usr/bin/env bash
# CubeIDE 헤드리스 빌드. 오류가 하나라도 있거나 .elf가 안 나오면 exit 1.
#   bash tools/build.sh [Debug|Release]
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CONF="${1:-Debug}"
IDE="${CUBEIDE:-/Applications/STM32CubeIDE.app/Contents/MacOS/stm32cubeide}"
WS="$(mktemp -d)"                      # 임시 워크스페이스: 사용자의 CubeIDE 워크스페이스를 건드리지 않음
LOG="$WS/build.log"
trap 'rm -rf "$WS"' EXIT

"$IDE" --launcher.suppressErrors -nosplash \
  -application org.eclipse.cdt.managedbuilder.core.headlessbuild \
  -data "$WS" -import "$ROOT" -cleanBuild "auto-mobile/$CONF" >"$LOG" 2>&1 || true

grep -E "Build Finished|error:|warning:" "$LOG" || true
if grep -q "Build Finished. 0 errors" "$LOG" && [ -f "$ROOT/$CONF/auto-mobile.elf" ]; then
  echo "BUILD OK: $CONF/auto-mobile.elf"
else
  echo "BUILD FAIL (로그 끝부분):"; tail -30 "$LOG"; exit 1
fi
