.PHONY: all test clean

all:
	@rm -f build/sketch.bin
	./tools/build_sakura.sh
	@mkdir -p build
	@set -e; for ext in elf map bin; do \
		source="platform/sakura/ReleaseBin/sakura_sketch.$$ext"; \
		test -s "$$source"; \
		cp "$$source" "build/sketch.$$ext.tmp"; \
		mv -f "build/sketch.$$ext.tmp" "build/sketch.$$ext"; \
	done

test:
	cmake -S . -B build/pc
	cmake --build build/pc
	ctest --test-dir build/pc --output-on-failure

clean:
	rm -rf build platform/sakura/ReleaseBin
