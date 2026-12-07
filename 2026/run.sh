#!/bin/sh

AOC2026_ROOT_DIR="$(dirname $0)"
AOC2026_BIN_NAME="aoc"

BUILD_FLAGS="-std=c11 -Wno-gnu-zero-variadic-macro-arguments -Wno-undefined-internal"
TEST_FLAGS="$BUILD_FLAGS -Wno-unused-function"
LINT_STRICT_FLAGS="$BUILD_FLAGS -Wno-declaration-after-statement -Wno-pre-c11-compat -Wno-padded -Wno-implicit-void-ptr-cast"
LINT_LAX_FLAGS="$LINT_STRICT_FLAGS -Wno-switch-enum -Wno-covered-switch-default -Wno-poison-system-directories"

build() {
	mkdir -p $AOC2026_ROOT_DIR/bin
	clang $AOC2026_ROOT_DIR/src/main.c -Wall -Wextra -Wpedantic $BUILD_FLAGS -o $AOC2026_ROOT_DIR/bin/$AOC2026_BIN_NAME "$@"
}

lint() {
	clang $AOC2026_ROOT_DIR/src/main.c -fsyntax-only -Weverything $LINT_LAX_FLAGS "$@"
}

slint() {
	clang $AOC2026_ROOT_DIR/src/main.c -fsyntax-only -Weverything $LINT_STRICT_FLAGS "$@"
}

clean() {
	rm -rf $AOC2026_ROOT_DIR/bin
}

run() {
	build && $AOC2026_ROOT_DIR/bin/$AOC2026_BIN_NAME "$@"
}

case "${1:-}" in
	build|lint|slint|clean|run|op_test)
		"$@"
		;;
	--info)
		echo "AoC 2026 run.sh"
		;;
	*)
		run "$@"
		;;
esac
