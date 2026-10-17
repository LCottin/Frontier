# Compiler and build settings
ROOT_DIR      = $(shell pwd)
BUILD_DIR     = $(ROOT_DIR)/build
SCRIPTS_DIR   = $(ROOT_DIR)/scripts
BUILD_BIN_DIR = $(BUILD_DIR)/bin

# Configure the project (run CMake if necessary)
.PHONY: prepare
prepare:
	@echo "Configuring project in $(ROOT_DIR)..."
	@mkdir -p $(BUILD_BIN_DIR)
	@cmake -S . -B $(BUILD_DIR)

# Build the project
.PHONY: build
build: prepare
	@echo "Building project..."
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
