# Compiler and build settings
ROOT_DIR          = $(shell pwd)
BUILD_DIR         = $(ROOT_DIR)/build
SCRIPTS_DIR       = $(ROOT_DIR)/scripts
# Binary started by `make run`
FRONTIER_BIN      ?= $(BUILD_DIR)/headless/bin/frontier

# Configure the project
.PHONY: prepare
prepare:
	@echo "Configuring project in $(ROOT_DIR)..."
	@mkdir -p $(BUILD_DIR)

# Install dependencies
.PHONY: install_dependencies
install_dependencies:
	@echo "Installing dependencies..."
	@$(SCRIPTS_DIR)/install.bash

# Build the project
.PHONY: build_headless
build_headless: prepare
	@echo "Building headless project..."
	@cmake --workflow --preset headless

# Build the project
.PHONY: build_gui
build_gui: prepare
	@echo "Building gui project..."
	@cmake --workflow --preset gui

# Build the gui library (linux)
.PHONY: build_gui_linux
build_gui_linux: prepare
	@echo "Building gui project (linux)..."
	@cmake --workflow --preset gui_linux

# Build the unit tests
.PHONY: build_unit_tests
build_unit_tests: prepare
	@cmake --workflow --preset unit_tests

# Build the integration tests
.PHONY: build_integration_tests
build_integration_tests: prepare
	@cmake --workflow --preset integration_tests

# Build all with unit and integration tests
.PHONY: build_all
build_all: prepare
	@cmake --workflow --preset all

# Clean the build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)

# Run the project
.PHONY: run
run:
	@test -x "$(FRONTIER_BIN)" || { echo "$(FRONTIER_BIN) not found, run 'make build_headless' first"; exit 1; }
	@echo "Running $(FRONTIER_BIN)..."
	@"$(FRONTIER_BIN)"

# Install the project (optional)
.PHONY: install
install:
	@echo "Installing project..."
	$(SCRIPTS_DIR)/install.bash

# Run unit tests
.PHONY: run_unit_tests
run_unit_tests:
	@echo "Running unit tests..."
	ctest --preset unit_tests

# Run integration tests
.PHONY: run_integration_tests
run_integration_tests:
	@echo "Running integration tests..."
	ctest --preset integration_tests

# Run all tests
.PHONY: run_all_tests
run_all_tests:
	@echo "Running all tests..."
	ctest --preset all

# Run failed tests
.PHONY: run_failed_tests
run_failed_tests:
	@echo "Running all failed tests..."
	ctest --preset all --rerun-failed

# Run coverage analysis
.PHONY: check_coverage
check_coverage:
	@rm -rf $(BUILD_DIR)/coverage
	@cmake --workflow --preset coverage
	@ctest --preset coverage
	@$(SCRIPTS_DIR)/generate_coverage.bash $(ROOT_DIR) $(BUILD_DIR)/coverage

# Run lint analysis
.PHONY: lint
lint:
	@echo "Running lint analysis..."
	@cmake --preset lint
	@python3 $(SCRIPTS_DIR)/generate_clang_tidy_config.py
	@$(SCRIPTS_DIR)/lint.bash

# Show available build targets
.PHONY: help
help:
	@echo "Usage:"
	@echo "  make <target>"
	@echo ""
	@echo "Targets:"
	@echo "  prepare                 Configure the project build directory"
	@echo "  install_dependencies    Install project dependencies"
	@echo "  build_headless          Build the headless project"
	@echo "  build_gui               Build the GUI project"
	@echo "  build_gui_linux         Build the GUI project (Linux)"
	@echo "  build_unit_tests        Build the unit tests"
	@echo "  build_integration_tests Build the integration tests"
	@echo "  build_all               Build all targets with unit and integration tests"
	@echo "  clean                   Clean build artifacts"
	@echo "  run                     Run the project, override binary with FRONTIER_BIN=<path>"
	@echo "  install                 Install the project"
	@echo "  run_unit_tests          Run unit tests"
	@echo "  run_integration_tests   Run integration tests"
	@echo "  run_all_tests           Run all tests"
	@echo "  run_failed_tests        Rerun failed tests"
	@echo "  check_coverage          Run coverage analysis"
	@echo "  lint                    Run lint analysis"
	@echo "  help                    Show this help message"
