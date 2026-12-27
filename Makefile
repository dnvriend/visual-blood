# Visual Blood — Blood 0.0.19 native macOS & CLI workspace
export PATH := $(HOME)/.blood/bin:$(HOME)/.local/bin:$(PATH)

APP_NAME    := Visual Blood
CLI_BIN     := visual-blood
PKG_PREFIX  := visual_blood
INCLUDE_GUI := yes
BLOOD_VER   := 0.0.19
PREFIX_BIN  ?= $(HOME)/.local/bin
APP_DIR     ?= /Applications

.DEFAULT_GOAL := help

.PHONY: help pipeline doctor lock check lint quality test sanitize build dist dist-verify install uninstall reinstall security ai-map run-cli run-gui parity clean

pipeline: pipeline-banner-doctor doctor pipeline-banner-lock lock pipeline-banner-check check pipeline-banner-lint lint pipeline-banner-quality quality pipeline-banner-test test pipeline-banner-build build pipeline-banner-dist dist pipeline-banner-dist-verify dist-verify pipeline-banner-security security ## PRIMARY ENTRY POINT: doctor, lock, check, lint, quality, test, build, dist, dist-verify, security (fail-fast)

.NOTPARALLEL: pipeline

pipeline-banner-%:
	@echo "==> pipeline: $*"

help: ## Show this help
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | awk 'BEGIN {FS = ":.*?## "}; {printf "  \033[36m%-18s\033[0m %s\n", $$1, $$2}'

doctor: ## Verify Blood toolchain and native macOS build tools
	@command -v blood >/dev/null || { echo "ERROR: blood not found on PATH"; exit 1; }
	@blood --version | grep -q "$(BLOOD_VER)" || { echo "ERROR: expected blood $(BLOOD_VER), got: $$(blood --version)"; exit 1; }
	@command -v clang >/dev/null || { echo "ERROR: clang not found"; exit 1; }
	@command -v codesign >/dev/null || { echo "ERROR: codesign not found"; exit 1; }
	@command -v bandage >/dev/null || { echo "ERROR: bandage not found on PATH"; exit 1; }
	@blood --version
	@bandage --version

lock: ## Fetch and lock Blood package dependencies when needed
	@if [ "$(INCLUDE_GUI)" = "yes" ] && [ ! -f package.lock ]; then blood pkg lock; fi

check: ## Typecheck, ownership check, and capability audit (all errors at once)
	blood check --all-errors --format=compact

lint: ## Soundness, style, and dead-code lints
	blood lint --dead

quality: ## Static architecture, dead-code, unused-dep, duplication & complexity gate (bandage)
	bandage

test: ## Run all unit, core, CLI, and headless GUI tests with underflow/overflow guards
	blood test --guard

sanitize: ## Run tests under AddressSanitizer
	blood test --asan

build: ## Compile release CLI (and GUI when enabled)
	@mkdir -p dist
	blood build $(PKG_PREFIX)_cli.main --release --opt 2 --lto thin -o dist/$(CLI_BIN)
ifeq ($(INCLUDE_GUI),yes)
	blood build $(PKG_PREFIX)_gui.main --release --opt 2 --lto thin -o dist/$(CLI_BIN)-gui
endif

dist: build ## Strip, sign, and package dist/$(CLI_BIN) and (if GUI) dist/$(APP_NAME).app
	./scripts/dist.sh "$(APP_NAME)" "$(CLI_BIN)" "$(INCLUDE_GUI)"

dist-verify: ## Verify codesign, zero Homebrew dylibs, binary size budget, and env -i smoke launch
	./scripts/dist-verify.sh "$(APP_NAME)" "$(CLI_BIN)" "$(INCLUDE_GUI)"

install: dist dist-verify ## Install signed CLI to $(PREFIX_BIN) (and .app to $(APP_DIR) when GUI enabled)
	@mkdir -p "$(PREFIX_BIN)"
	install -m 0755 "dist/$(CLI_BIN)" "$(PREFIX_BIN)/$(CLI_BIN)"
	codesign --verify --strict "$(PREFIX_BIN)/$(CLI_BIN)"
	@echo "Installed CLI: $(PREFIX_BIN)/$(CLI_BIN) ($$($(PREFIX_BIN)/$(CLI_BIN) --version))"
ifeq ($(INCLUDE_GUI),yes)
	@mkdir -p "$(APP_DIR)"
	rm -rf "$(APP_DIR)/$(APP_NAME).app"
	cp -R "dist/$(APP_NAME).app" "$(APP_DIR)/$(APP_NAME).app"
	codesign --verify --strict "$(APP_DIR)/$(APP_NAME).app"
	@echo "Installed GUI: $(APP_DIR)/$(APP_NAME).app"
endif

uninstall: ## Remove installed CLI from $(PREFIX_BIN) (and .app from $(APP_DIR)); keeps user config/data
	rm -f "$(PREFIX_BIN)/$(CLI_BIN)"
	@echo "Removed CLI: $(PREFIX_BIN)/$(CLI_BIN)"
ifeq ($(INCLUDE_GUI),yes)
	rm -rf "$(APP_DIR)/$(APP_NAME).app"
	@echo "Removed GUI: $(APP_DIR)/$(APP_NAME).app"
endif

reinstall: uninstall install ## Cleanly rebuild, verify, and reinstall CLI (and .app when GUI enabled)

security: ## Ban unsafe outside ffi/ and run gitleaks if installed
	./scripts/security-check.sh

ai-map: ## Single-call structural map + JSON diagnostics for AI agents
	blood map --sig --deps --smells
	blood check --all-errors --json

run-cli: ## Run CLI in dev mode
	blood run $(PKG_PREFIX)_cli.main -- --version

run-gui: ## Launch native macOS GUI window in dev mode
ifeq ($(INCLUDE_GUI),yes)
	blood run $(PKG_PREFIX)_gui.main
else
	@echo "GUI is disabled in this project (include_gui=no)."
endif

parity: ## Run blood-anything differential gate if configured
	@command -v blood-anything >/dev/null || { echo "blood-anything not installed (cargo install blood-anything)"; exit 1; }
	blood-anything gate .

clean: ## Remove build artifacts and local Blood store cache
	rm -rf dist build target .blood
