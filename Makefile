###############################################################################
# This file is part of "Patrick's Programming Library Toolkit", ppltk.
# Web: https://github.com/pfedick/ppltk
#
###############################################################################
# Copyright (c) 2024, Patrick Fedick <patrick@pfp.de>
# All rights reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are met:
#
# 1. Redistributions of source code must retain the above copyright notice,
#    this list of conditions and the following disclaimer.
# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDER AND CONTRIBUTORS "AS IS"
# AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
# IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
# ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER AND CONTRIBUTORS BE
# LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
# CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
# SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
# INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
# CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
# ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
# THE POSSIBILITY OF SUCH DAMAGE.
###############################################################################

PREFIX ?= /usr/local
BUILD_DIR := build
BUILD_RELEASE := $(BUILD_DIR)/release
BUILD_DEBUG := $(BUILD_DIR)/debug

# Executable file extension based on OS
ifeq ($(OS),Windows_NT)
EXE = .exe
else
EXE =
endif


.PHONY: all release debug demo install install_home clean fonts res

all: release

release:
	cmake -S . -B $(BUILD_RELEASE) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_RELEASE) --target ppltk -j
	ln -sf build/release/compile_commands.json compile_commands.json

debug:
	cmake -S . -B $(BUILD_DEBUG) -DCMAKE_BUILD_TYPE=Debug
	cmake --build $(BUILD_DEBUG) --target ppltk -j
	ln -sf build/debug/compile_commands.json compile_commands.json

demo:
	cmake -S . -B $(BUILD_DEBUG) -DCMAKE_BUILD_TYPE=Debug -DPPLTK_BUILD_DEMO=ON
	cmake --build $(BUILD_DEBUG) --target ppltk_demo -j
	ln -sf build/debug/compile_commands.json compile_commands.json
	cp $(BUILD_DEBUG)/ppltk$(EXE) .

install: release
	cmake --install $(BUILD_RELEASE) --prefix "$(PREFIX)"

install_home: release
	cmake --install $(BUILD_RELEASE) --prefix "$(HOME)"

clean:
	rm -rf $(BUILD_DIR) compile ppltk ppltk.exe *.core

fonts:
	-rm -rf resources/*.fnt6
	-mkdir -p resources
	pplfontmaker -t resources/liberationsans.fnt6 -q /usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf -s "8,10,12,14,16,18,20,24,30" --idn --aa4 -n "LiberationSans" --zlib -6
	pplfontmaker -t resources/liberationsans.fnt6 -q /usr/share/fonts/liberation-sans/LiberationSans-Bold.ttf -s "8,10,12,14,16,18,20,24,30" --idn --aa4 -n "LiberationSans" --zlib -6 --isbold
	pplfontmaker -t resources/liberationmono.fnt6 -q /usr/share/fonts/liberation-mono/LiberationMono-Regular.ttf -s "7,8,10,12,14" --idn --aa4 -n "LiberationMono" --zlib -6
	pplfontmaker -t resources/liberationmono.fnt6 -q /usr/share/fonts/liberation-mono/LiberationMono-Bold.ttf -s "7,8,10,12,14" --idn --aa4 -n "LiberationMono" --zlib -6 --isbold

res:
	-pplgenresource -b resources -c resources/resources.conf -t resources/res.h -l PPLTK_RESOURCES
