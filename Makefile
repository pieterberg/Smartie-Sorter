# Project name: Smartie Sorter 3000
# File name:    Makefile
# File type:    GNU Makefile
# Created by:   Pieter van den Berg
# Created on:   5 July 2026

# Set the default target to the upload-smartie-sorter command
.PHONY: default
default: 
	upload-smartie-sorter

# View the ports of the attached Arduino boards
.PHONY: ports
ports:
	uv run --project build_environment --locked pio device list

# Lint the smartie_sorter.cpp application
.PHONY: check-smartie-sorter
check:
	uv run --project build_environment --locked pio check -e smartie_sorter

# Compile the smartie_sorter.cpp application
.PHONY: compile-smartie-sorter
compile-smartie-sorter:
	uv run --project build_environment --locked pio run -e smartie_sorter

# Upload the smartie_sorter.cpp application to the Arduino Nano R4 board
.PHONY: upload-smartie-sorter
upload-smartie-sorter:
	uv run --project build_environment --locked pio run -e smartie_sorter -t upload --upload-port ${port}

# Delete the build folder for the smartie_sorter.cpp application
.PHONY: clean-smartie-sorter
clean:
	uv run --project build_environment --locked pio run -e smartie_sorter -t clean

# Lint the management.cpp application
.PHONY: check-management
check-management:
	uv run --project build_environment --locked pio check -e management

# Compile the management.cpp application
.PHONY: compile-management
compile-management:
	uv run --project build_environment --locked pio run -e management

# Upload the management.cpp application to the Arduino Nano R4 board
.PHONY: upload-management
upload-management: 
	uv run --project build_environment --locked pio run -e management -t upload --upload-port ${port}

# Delete the build folder for the management.cpp application
.PHONY: clean-management
clean-management:
	uv run --project build_environment --locked pio run -e management -t clean

# Use all of the C++ directories from the static_analysis environment for the Clang-Format commands
clang_format_directories := smartie_sorter management configuration TCS3200_colour_sensor

# Check the formatting of the C++ codebase using Clang-Format
.PHONY: check-formatting 
check-formatting:
	find $(clang_format_directories) -type f -a \( -name "*.cpp" -o -name "*.h" \) -exec uv run --project build_environment --locked clang-format --dry-run --Werror {} +

# Fix the formatting of the C++ codebase using Clang-Format
.PHONY: fix-formatting
fix-formatting:
	find $(clang_format_directories) -type f -a \( -name "*.cpp" -o -name "*.h" \) -exec uv run --project build_environment --locked clang-format -i {} +

