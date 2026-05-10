SHELL := /bin/bash
ARGS = -std=c++20 -Wall -Wextra -I$(INCLUDEPATH)
CXX = clang++
INCLUDEPATH = include
SRC_PATH = src
BIN_PATH = "./build/bin"
OBJ_PATH = "./build/obj"

EXCUTABLE = als

SRCS = $(shell find $(SRC_PATH) -name "*.cpp")
OBJS = $(SRCS:$(SRC_PATH)/%.cpp=$(OBJ_PATH)/%.o)

all: $(BIN_PATH)/$(EXCUTABLE)
	@echo "Build complete!"
	@echo "Source files:"
	@$(call displayFileTree,$(SRC_PATH))
	@echo "Include files:"
	@$(call displayFileTree,$(INCLUDEPATH))

define displayFileTree
    displayFileTree() { \
        local path="$$1"; \
        local indent="$$2"; \
        if [[ -z "$$indent" ]]; then \
            echo "- $$path"; \
        else \
            echo "$$indent\- $${path##*/}"; \
        fi; \
        for file in "$$path"/*; do \
            [[ -e "$$file" ]] || continue; \
            if [[ -f "$$file" ]]; then \
                echo "$$indent | - $${file##*/}"; \
            elif [[ -d "$$file" ]]; then \
                displayFileTree "$$file" "$$indent  "; \
            fi; \
        done; \
    }; \
    displayFileTree "$(1)" ""
endef

$(OBJ_PATH)/%.o: $(SRC_PATH)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(ARGS) -c $< -o $@

$(BIN_PATH)/$(EXCUTABLE): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $^ -o $@

.PHONY: tree clean

tree:
	@$(call displayFileTree,.)

clean:
	rm -rf $(BIN_PATH)/* $(OBJ_PATH)/*