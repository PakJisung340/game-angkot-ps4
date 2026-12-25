TITLE      := Simulasi Supir Angkot
VERSION    := 1.00
TITLE_ID   := ANGK00001
CONTENT_ID := IV0000-ANGK00001_00-SIMULASIANGKOT00

T      := $(OO_PS4_TOOLCHAIN)
BIN    := $(T)/bin/linux
PKG    := $(BIN)/PkgTool.Core
CXX    := clang++
LD     := ld.lld
FLAGS  := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -O2 -isysroot $(T) -isystem $(T)/include/c++/v1 -isystem $(T)/include -Ithird_party/ps4gl/include -Ithird_party/ps4gl/src -Ibuild -D_GNU_SOURCE
LDFLAGS := -m elf_x86_64 -pie --script $(T)/link.x --eh-frame-hdr -L$(T)/lib -lc -lkernel -lc++ -lSceVideoOut -lSceGnmDriver -lSceSystemService -lSceSysmodule -lSceUserService -lScePad -lSceAudioOut $(T)/lib/crt1.o
MODULES := sce_module/libc.prx sce_module/libSceFios2.prx
SUARA   := assets/audio/dialog.pak assets/audio/npc.pak assets/audio/efek.pak

all: $(CONTENT_ID).pkg

build:
	mkdir -p build
build/main.o: src/main.cpp src/render.h src/aset.h src/jakarta.h src/orang.h src/ramai.h src/kendaraan.h src/kelahi.h src/cerita.h src/suara.h src/bunyi.h src/warung.h src/spbu.h src/rumah.h src/gpu.h build/shader_angkot.h | build
	$(CXX) $(FLAGS) -o $@ $<
build/shader_angkot.h: $(wildcard shaders/*) tools/buat_shader.py | build
	python3 tools/buat_shader.py
build/ps4gl.o: third_party/ps4gl/src/ps4gl.cpp | build
	$(CXX) $(FLAGS) -std=c++17 -o $@ $<
build/heap.o: third_party/ps4gl/src/ps4gl_heap.c | build
	clang $(subst -isystem $(T)/include/c++/v1,,$(FLAGS)) -w -o $@ $<

eboot.bin: build/main.o build/ps4gl.o build/heap.o
	$(LD) $^ -o build/game.elf $(LDFLAGS)
	$(BIN)/create-fself -in=build/game.elf -out=build/game.oelf --eboot eboot.bin --paid 0x3800000000000011

sce_module/%.prx: $(T)/src/modules/%.prx
	mkdir -p sce_module && cp $< $@
sce_sys/about/right.sprx: $(T)/src/modules/right.sprx
	mkdir -p sce_sys/about && cp $< $@

sce_sys/param.sfo: Makefile
	$(PKG) sfo_new $@
	$(PKG) sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(PKG) sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	$(PKG) sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 8388608
	$(PKG) sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	$(PKG) sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	$(PKG) sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	$(PKG) sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	$(PKG) sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	$(PKG) sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	$(PKG) sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'

pkg.gp4: eboot.bin sce_sys/about/right.sprx sce_sys/param.sfo sce_sys/icon0.png sce_sys/pic1.png $(MODULES) $(SUARA)
	$(BIN)/create-gp4 -out $@ --content-id=$(CONTENT_ID) --files "$^"

$(CONTENT_ID).pkg: pkg.gp4
	$(PKG) pkg_build $< .

clean:
	rm -rf build eboot.bin pkg.gp4 *.pkg sce_sys/param.sfo sce_sys/about sce_module
