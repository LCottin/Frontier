# Compiler and build settings
ROOT_DIR      = $(shell pwd)
BUILD_DIR     = $(ROOT_DIR)/build
SCRIPTS_DIR   = $(ROOT_DIR)/scripts
BUILD_BIN_DIR = $(BUILD_DIR)/bin

# Configure the project
.PHONY: prepare
prepare:
	@echo "Configuring project in $(ROOT_DIR)..."
	@mkdir -p $(BUILD_BIN_DIR)

# Install dependencies
.PHONY: install_dependencies
install_dependencies:
	@echo "Installing dependencies..."
	@$(SCRIPTS_DIR)/install.bash

# Build the project
.PHONY: build_headless
build_headless: prepare
	@echo "Building headless project..."
	@cmake -S . -B $(BUILD_DIR)
	@$(MAKE) -C $(BUILD_DIR) --no-print-directory

# Build the project
.PHONY: build_gui
build_gui: prepare
	@echo "Building headless project..."
	@cmake -S . -B $(BUILD_DIR) -DBUILD_GODOT_RENDERING=ON
	@$(MAKE) -C $(BUILD_DIR) --no-print-directory

# Build the unit tests
.PHONY: build_unit_tests
build_unit_tests: prepare
	@cmake -S . -B $(BUILD_DIR) -DBUILD_UNIT_TESTS=ON
	@$(MAKE) -C $(BUILD_DIR) --no-print-directory

# Build the integration tests
.PHONY: build_integration_tests
build_integration_tests: prepare
	@cmake -S . -B $(BUILD_DIR) -DBUILD_INTEGRATION_TESTS=ON
	@$(MAKE) -C $(BUILD_DIR) --no-print-directory

# Build all with unit and integration tests
.PHONY: build_all
build_all: prepare
	@cmake -S . -B $(BUILD_DIR) -DBUILD_UNIT_TESTS=ON -DBUILD_INTEGRATION_TESTS=ON -DBUILD_GODOT_RENDERING=ON
	@$(MAKE) -C $(BUILD_DIR) --no-print-directory

# Clean the build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)

# Run the project
.PHONY: run
run:
	@echo "Running project..."
	@$(BUILD_BIN_DIR)/frontier

# Install the project (optional)
.PHONY: install
install:
	@echo "Installing project..."
	$(SCRIPTS_DIR)/install.sh

# Run unit tests
.PHONY: run_unit_tests
run_unit_tests:
	@echo "Running unit tests..."
	ctest --test-dir $(BUILD_DIR) --output-on-failure -L unit

# Run integration tests
.PHONY: run_integration_tests
run_integration_tests:
	@echo "Running integration tests..."
	ctest --test-dir $(BUILD_DIR) --output-on-failure -L integration

# Run all tests
.PHONY: run_all_tests
run_all_tests:
	@echo "Running all tests..."
	ctest --test-dir $(BUILD_DIR) --output-on-failure

# Run failed tests
.PHONY: run_failed_tests
run_failed_tests:
	@echo "Running all failed tests..."
	ctest --test-dir $(BUILD_DIR) --output-on-failure --rerun-failed

# Run coverage analysis
.PHONY: check_coverage
check_coverage:
	@$(MAKE) clean
	@cmake -S . -B $(BUILD_DIR) \
		-DENABLE_COVERAGE=ON \
		-DCMAKE_BUILD_TYPE=Debug \
		-DBUILD_UNIT_TESTS=ON \
		-DBUILD_INTEGRATION_TESTS=ON
	@$(MAKE) -C $(BUILD_DIR) --no-print-directory -j8
	@$(MAKE) run_all_tests
	@$(SCRIPTS_DIR)/generate_coverage.bash $(ROOT_DIR) $(BUILD_DIR)
