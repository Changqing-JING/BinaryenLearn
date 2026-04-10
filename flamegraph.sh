#!/bin/bash
set -e

SCRIPT_DIR="$(dirname "$(realpath "$0")")"
FLAMEGRAPH_DIR="$SCRIPT_DIR/FlameGraph"
BUILD_DIR="$SCRIPT_DIR/build"
BINARY="$BUILD_DIR/BinaryenLearn"
PERF_DATA="$SCRIPT_DIR/perf.data"
FLAMEGRAPH_SVG="$SCRIPT_DIR/flamegraph.svg"

if [ ! -d "$FLAMEGRAPH_DIR/stackcollapse-perf.pl" ] && [ ! -f "$FLAMEGRAPH_DIR/stackcollapse-perf.pl" ]; then
  echo "FlameGraph submodule not initialized, fetching..."
  git -C "$SCRIPT_DIR" submodule update --init FlameGraph
fi

if [ ! -x "$BINARY" ]; then
  echo "Binary not found, building..."
  mkdir -p "$BUILD_DIR"
  cd "$BUILD_DIR"
  cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo
  make -j"$(nproc)"
  cd "$SCRIPT_DIR"
fi

echo "Recording perf data..."
perf record -F 99 -g -o "$PERF_DATA" -- "$BINARY"

echo "Generating flamegraph..."
perf script -i "$PERF_DATA" \
  | "$FLAMEGRAPH_DIR/stackcollapse-perf.pl" \
  | tee "$SCRIPT_DIR/folded.txt" \
  | "$FLAMEGRAPH_DIR/flamegraph.pl" > "$FLAMEGRAPH_SVG"

echo "Generating flat text report..."
perf report -i "$PERF_DATA" --stdio -n --no-children 2>/dev/null \
  | head -60 > "$SCRIPT_DIR/perf-report.txt"

echo "Flamegraph saved to: $FLAMEGRAPH_SVG"
echo "Folded stacks:       $SCRIPT_DIR/folded.txt"
echo "Flat report:         $SCRIPT_DIR/perf-report.txt"
