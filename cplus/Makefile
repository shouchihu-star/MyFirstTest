# 備援用的簡易 Makefile（在還沒安裝 CMake 時可直接用）
# 用法：
#   make            編譯全部
#   make calculator 只編譯計算機
#   make run-calculator  編譯並執行
#   make clean      清掉 build/

CXX      ?= clang++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -g
BUILDDIR := build/bin

SRCS := $(wildcard src/*.cpp)
BINS := $(patsubst src/%.cpp,$(BUILDDIR)/%,$(SRCS))

.PHONY: all clean
all: $(BINS)

$(BUILDDIR)/%: src/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

# 針對每支程式產生 <name> 與 run-<name> 目標
define PROG_RULES
.PHONY: $(1) run-$(1)
$(1): $(BUILDDIR)/$(1)
run-$(1): $(BUILDDIR)/$(1)
	./$(BUILDDIR)/$(1)
endef
$(foreach s,$(SRCS),$(eval $(call PROG_RULES,$(patsubst src/%.cpp,%,$(s)))))

clean:
	rm -rf build
