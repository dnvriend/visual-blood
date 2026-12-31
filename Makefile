# Visual Blood — 100% pure Blood 0.0.28 RAD IDE & CLI workspace (powered by BloodSwiftKit v0.14.0)
export PATH := $(HOME)/.blood/bin:$(PATH):$(HOME)/.local/bin

APP_NAME    := VisualBlood
CLI_BIN     := visual-blood
PKG_PREFIX  := visual_blood
INCLUDE_GUI := yes
BLOOD_VER   := 0.0.28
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
	@if [ "$(INCLUDE_GUI)" = "yes" ]; then \
		if [ ! -f package.lock ]; then blood pkg lock; else blood pkg fetch; fi; \
	fi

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

build: lock ## Compile release CLI, fat static driver library, and 100% pure-Blood native macOS RAD IDE
	@mkdir -p dist
	blood build visual_blood_drivers --release --opt 2 --emit staticlib -o dist/libvisual_blood_drivers.a
	blood build $(PKG_PREFIX)_cli.main --release --opt 2 --lto thin -o dist/$(CLI_BIN)
ifeq ($(INCLUDE_GUI),yes)
	blood build $(PKG_PREFIX)_gui.main --release --opt 2 --lto thin -o dist/$(CLI_BIN)-gui
endif

dist: build ## Strip, sign, and package dist/$(CLI_BIN) and dist/$(APP_NAME).app
	./scripts/dist.sh "$(APP_NAME)" "$(CLI_BIN)" "$(INCLUDE_GUI)"

dist-verify: ## Verify codesign, zero Homebrew dylibs, binary size budget, and env -i smoke launch
	./scripts/dist-verify.sh "$(APP_NAME)" "$(CLI_BIN)" "$(INCLUDE_GUI)"

install: dist dist-verify ## Install signed CLI to $(PREFIX_BIN) and .app to $(APP_DIR)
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

uninstall: ## Remove installed CLI from $(PREFIX_BIN) and .app from $(APP_DIR)
	rm -f "$(PREFIX_BIN)/$(CLI_BIN)"
	@echo "Removed CLI: $(PREFIX_BIN)/$(CLI_BIN)"
ifeq ($(INCLUDE_GUI),yes)
	rm -rf "$(APP_DIR)/$(APP_NAME).app"
	@echo "Removed GUI: $(APP_DIR)/$(APP_NAME).app"
endif

reinstall: uninstall install ## Cleanly rebuild, verify, and reinstall CLI and .app

security: ## Ban unsafe outside ffi/, ban Swift/Obj-C in pkg/apps, and run gitleaks
	./scripts/security-check.sh

ai-map: ## Single-call structural map + JSON diagnostics for AI agents
	blood map --sig --deps --smells
	blood check --all-errors --json

run-cli: ## Run CLI in dev mode
	blood run $(PKG_PREFIX)_cli.main -- --version

run-gui: dist ## Build, sign, and launch native macOS Visual Blood.app
ifeq ($(INCLUDE_GUI),yes)
	open "dist/$(APP_NAME).app"
else
	@echo "GUI is disabled in this project (include_gui=no)."
endif

parity: ## Run blood-anything differential gate if configured
	@command -v blood-anything >/dev/null || { echo "blood-anything not installed (cargo install blood-anything)"; exit 1; }
	blood-anything gate .

clean: ## Remove build artifacts and local Blood store cache
	rm -rf dist build target .blood apps/gui/build

# Canonical Bloodshot media pipeline (hero, architecture, feature stills, 1280x640 OG card, 1080p60 showcase)
BLOODSHOT_DIR ?= /Users/dennisvriend/projects/blood-study/bloodshot
MEDIA_SLUG    ?= visual_blood

.PHONY: media-stage media-verify media-stills media-video media-clean

media-stage: ## Stage media/bloodshot into Bloodshot studies workspace
	mkdir -p "$(BLOODSHOT_DIR)/src/examples/studies/$(MEDIA_SLUG)"
	rsync -a --delete media/bloodshot/ "$(BLOODSHOT_DIR)/src/examples/studies/$(MEDIA_SLUG)/"

media-verify: media-stage ## Verify Bloodshot film (must report CLEAN)
	cd "$(BLOODSHOT_DIR)" && ./scripts/bloodshot verify "$(MEDIA_SLUG)"

media-stills: media-verify ## Export canonical hero, architecture, workspace, palette, and 1280x640 OG social stills
	mkdir -p docs/media
	cd "$(BLOODSHOT_DIR)" && ./target/$(MEDIA_SLUG) --stills target/$(MEDIA_SLUG)-stills --at f90,f200,f390,f540 --json
	ffmpeg -y -loglevel error -i "$(BLOODSHOT_DIR)/target/$(MEDIA_SLUG)-stills/f90.png"  -pix_fmt rgb24 -compression_level 9 docs/media/hero.png
	ffmpeg -y -loglevel error -i "$(BLOODSHOT_DIR)/target/$(MEDIA_SLUG)-stills/f200.png" -pix_fmt rgb24 -compression_level 9 docs/media/architecture.png
	ffmpeg -y -loglevel error -i "$(BLOODSHOT_DIR)/target/$(MEDIA_SLUG)-stills/f390.png" -pix_fmt rgb24 -compression_level 9 docs/media/feature-ide.png
	ffmpeg -y -loglevel error -i "$(BLOODSHOT_DIR)/target/$(MEDIA_SLUG)-stills/f540.png" -pix_fmt rgb24 -compression_level 9 docs/media/feature-palette.png
	ffmpeg -y -loglevel error -i docs/media/hero.png -vf "crop=1920:960:0:60,scale=1280:640:flags=lanczos" -pix_fmt rgb24 -compression_level 9 docs/media/og-social.png

media-video: media-verify ## Render 1080p60 showcase video and run Bloodshot QA gate
	mkdir -p build/media
	cd "$(BLOODSHOT_DIR)" && ./scripts/bloodshot render "$(MEDIA_SLUG)" "$(CURDIR)/build/media/showcase.mp4" --preset print
	cd "$(BLOODSHOT_DIR)" && ./scripts/bloodshot qa --video "$(CURDIR)/build/media/showcase.mp4"

media-clean: ## Remove staged film from Bloodshot studies workspace
	rm -rf "$(BLOODSHOT_DIR)/src/examples/studies/$(MEDIA_SLUG)"
